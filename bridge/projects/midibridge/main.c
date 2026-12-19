// USB serial to MIDI bridge for THEA1200.
//
//   THEA1200 serial port  -->  MIDI Out (GP0), and the USB synth if there is one
//   MIDI In (GP1) and the USB synth  -->  THEA1200 serial port, merged
//
// The bytes on the serial port are plain MIDI, as an Amiga MIDI interface would see them.
#include "hardware/clocks.h"
#include "hardware/irq.h"
#include "hardware/uart.h"
#include "pico/stdlib.h"
#include "tusb.h"
#include "midi.h"
#include "status_led.h"
#if SYNTH_USB
#include "synth_usb.h"
#endif

#define MIDI_UART uart0
#define MIDI_OUT_PIN 0
#define MIDI_IN_PIN 1
#define MIDI_BAUD 31250

// ---- 5-pin MIDI: received bytes go in a ring so none are lost ----
static uint8_t volatile rx_ring[1024];
static uint volatile rx_head, rx_tail;

static void on_uart_rx(void) {
  while (uart_is_readable(MIDI_UART)) {
    uint8_t const c = (uint8_t)uart_getc(MIDI_UART);
    uint const next = (rx_head + 1) % sizeof rx_ring;
    if (next != rx_tail) {
      rx_ring[rx_head] = c;
      rx_head = next;
    }
  }
}

static void din_init(void) {
  uart_init(MIDI_UART, MIDI_BAUD);
  gpio_set_function(MIDI_OUT_PIN, GPIO_FUNC_UART);
  gpio_set_function(MIDI_IN_PIN, GPIO_FUNC_UART);
  gpio_pull_up(MIDI_IN_PIN); // quiet when no MIDI In circuit is fitted
  irq_set_exclusive_handler(UART0_IRQ, on_uart_rx);
  irq_set_enabled(UART0_IRQ, true);
  uart_set_irqs_enabled(MIDI_UART, true, false);
}

static absolute_time_t led_flash_until;
static void activity(void) { led_flash_until = make_timeout_time_ms(30); }

// ---- THEA1200 to the synths ----
static uint8_t out_bytes[8];
static uint out_len, out_pos;

static void amiga_to_synths(void) {
  static midi_parser_t parser;
  while (out_pos < out_len && uart_is_writable(MIDI_UART)) uart_putc_raw(MIDI_UART, (char)out_bytes[out_pos++]);

  // Only take more once the last message has gone. That makes THEA1200 wait when it
  // sends faster than MIDI can carry, so nothing is lost.
  while (out_pos == out_len && tud_cdc_available()) {
    midi_packet_t p[2];
    int const n = midi_parse(&parser, (uint8_t)tud_cdc_read_char(), p);
    out_pos = out_len = 0;
    for (int i = 0; i < n; i++) {
      for (int k = 0; k < midi_packet_len(&p[i]); k++) out_bytes[out_len++] = p[i].b[1 + k];
#if SYNTH_USB
      synth_usb_send(&p[i]);
#endif
      activity();
    }
  }
}

// ---- the synths to THEA1200 ----
static absolute_time_t last_room;

static bool send_to_amiga(midi_merge_t *merge, int src, midi_packet_t const *p) {
  if (!tud_mounted()) return true; // nobody there: discard
  if (tud_cdc_write_available() < 4) {
    // Nobody is reading the port. Drop old notes rather than play them all later.
    if (absolute_time_diff_us(last_room, get_absolute_time()) > 250000) {
      tud_cdc_write_clear();
      merge->owner = -1;
    }
    return false;
  }
  last_room = get_absolute_time();
  bool close_first;
  if (!midi_merge_ok(merge, src, p, to_ms_since_boot(get_absolute_time()), &close_first)) return false;
  if (close_first) tud_cdc_write_char((char)0xF7);
  tud_cdc_write(&p->b[1], (uint32_t)midi_packet_len(p));
  tud_cdc_write_flush();
  activity();
  return true;
}

static void synths_to_amiga(void) {
  static midi_merge_t merge = {.owner = -1};
  static midi_parser_t parser;
  static midi_packet_t din[2];
  static int din_n, din_i;

  if (tud_cdc_write_available() >= 4) last_room = get_absolute_time();

  for (int budget = 16; budget > 0; budget--) {
    if (din_i == din_n) {
      if (rx_tail == rx_head) break;
      uint8_t const c = rx_ring[rx_tail];
      rx_tail = (rx_tail + 1) % sizeof rx_ring;
      din_n = midi_parse(&parser, c, din);
      din_i = 0;
    }
    if (din_i < din_n) {
      if (!send_to_amiga(&merge, 0, &din[din_i])) break;
      din_i++;
    }
  }
#if SYNTH_USB
  midi_packet_t p;
  for (int budget = 16; budget > 0 && synth_usb_peek(&p); budget--) {
    if (!send_to_amiga(&merge, 1, &p)) break;
    synth_usb_pop();
  }
#endif
}

// Blue: waiting for THEA1200. Green: connected. Purple: connected and USB synth found.
// White flash: MIDI passing. A plain Pico LED is on when connected and blinks off for MIDI.
static void update_led(void) {
  bool const busy = !time_reached(led_flash_until);
#if defined(PICO_DEFAULT_WS2812_PIN)
  uint32_t colour = LED_RGB(0, 0, 16);
  if (tud_mounted()) colour = LED_RGB(0, 16, 0);
#if SYNTH_USB
  if (tud_mounted() && synth_usb_ready()) colour = LED_RGB(14, 0, 14);
#endif
  status_led_set(busy ? LED_RGB(40, 40, 40) : colour);
#else
  status_led_set(tud_mounted() && !busy);
#endif
}

int main(void) {
#if SYNTH_USB
  set_sys_clock_khz(120000, true); // the USB-C plug needs a multiple of 12 MHz
#endif
  status_led_init();
  din_init();
#if SYNTH_USB
  synth_usb_start();
#endif
  tusb_rhport_init_t const init = {.role = TUSB_ROLE_DEVICE, .speed = TUSB_SPEED_FULL};
  tusb_init(0, &init);

  while (true) {
    tud_task();
    amiga_to_synths();
    synths_to_amiga();
    update_led();
  }
}
