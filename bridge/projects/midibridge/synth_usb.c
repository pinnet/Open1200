#include "synth_usb.h"
#include "pico/multicore.h"
#include "pico/stdlib.h"
#include "pico/util/queue.h"
#include "pio_usb.h"
#include "tusb.h"
#include "host/hcd.h"

#define PORT 1
#define CHECK_MS 2000  // how often to check the synth is still there
#define RETRY_MS 4000  // how long to give a new synth before starting again

static queue_t to_synth, from_synth;
static volatile bool ready;

// ---- second core only ----
static uint8_t midi_idx, daddr;
static bool check_waiting;
static int check_failures;

void tuh_midi_mount_cb(uint8_t idx, tuh_midi_mount_cb_t const *info) {
  midi_idx = idx;
  daddr = info->daddr;
  check_waiting = false;
  check_failures = 0;
  midi_packet_t old;
  while (queue_try_remove(&to_synth, &old)) {}
  ready = true;
}

void tuh_midi_umount_cb(uint8_t idx) {
  (void)idx;
  ready = false;
}

void tuh_midi_rx_cb(uint8_t idx, uint32_t bytes) {
  (void)bytes;
  midi_packet_t p;
  while (tuh_midi_packet_read(idx, p.b)) {
    p.b[0] &= 0x0F; // treat every cable as one
    if (midi_packet_len(&p)) queue_try_add(&from_synth, &p);
  }
}

static void check_done(tuh_xfer_t *xfer) {
  check_waiting = false;
  check_failures = xfer->result == XFER_RESULT_SUCCESS ? 0 : check_failures + 1;
}

// The board has a fixed pull-up on the plug's D+ wire, so an empty plug still looks
// occupied and unplugging can't be seen. So: ask the synth for its description every
// two seconds, and start again from the beginning if there's no synth or no answer.
static void check_synth(void) {
  static absolute_time_t next;
  static tusb_desc_device_t desc;
  if (is_nil_time(next)) next = make_timeout_time_ms(RETRY_MS);
  if (!time_reached(next)) return;
  next = make_timeout_time_ms(ready ? CHECK_MS : RETRY_MS);
  if (ready && check_failures < 2) {
    if (check_waiting) check_failures++;
    else check_waiting = tuh_descriptor_get_device(daddr, &desc, sizeof desc, check_done, 0);
    return;
  }
  check_waiting = false;
  check_failures = 0;
  hcd_event_device_remove(PORT, false);
  hcd_event_device_attach(PORT, false);
}

static void core1_main(void) {
  pio_usb_configuration_t cfg = PIO_USB_DEFAULT_CONFIG;
  cfg.pin_dp = BOARD_PLUG_DP_PIN;
  cfg.pinout = PIO_USB_PINOUT_DMDP; // D- is the pin below D+ on the CM board
  tuh_configure(PORT, TUH_CFGID_RPI_PIO_USB_CONFIGURATION, &cfg);
  tusb_rhport_init_t const init = {.role = TUSB_ROLE_HOST, .speed = TUSB_SPEED_FULL};
  tusb_init(PORT, &init);

  while (true) {
    tuh_task();
    check_synth();
    if (!ready) continue;
    midi_packet_t p;
    bool sent = false;
    while (queue_try_peek(&to_synth, &p) && tuh_midi_packet_write(midi_idx, p.b)) {
      queue_try_remove(&to_synth, &p);
      sent = true;
    }
    if (sent) tuh_midi_write_flush(midi_idx);
  }
}

// ---- first core ----
void synth_usb_start(void) {
  _Static_assert(BOARD_PLUG_DM_PIN == BOARD_PLUG_DP_PIN - 1, "check the pinout setting");
  queue_init(&to_synth, sizeof(midi_packet_t), 512);
  queue_init(&from_synth, sizeof(midi_packet_t), 512);
  multicore_launch_core1(core1_main);
}
bool synth_usb_ready(void) { return ready; }
void synth_usb_send(midi_packet_t const *p) { if (ready) queue_try_add(&to_synth, p); }
bool synth_usb_peek(midi_packet_t *p) { return queue_try_peek(&from_synth, p); }
void synth_usb_pop(void) { midi_packet_t p; queue_try_remove(&from_synth, &p); }
