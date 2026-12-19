#include "status_led.h"
#include "pico/stdlib.h"

#if defined(PICO_DEFAULT_WS2812_PIN)
#include "hardware/clocks.h"
#include "hardware/pio.h"
#include "ws2812.pio.h"

// PIO-USB uses pio0, so the LED has pio1 to itself.
static PIO const led_pio = pio1;
static uint led_sm;

void status_led_init(void) {
  uint const pin = PICO_DEFAULT_WS2812_PIN;
  uint const offset = (uint)pio_add_program(led_pio, &ws2812_program);
  led_sm = (uint)pio_claim_unused_sm(led_pio, true);
  pio_gpio_init(led_pio, pin);
  pio_sm_set_consecutive_pindirs(led_pio, led_sm, pin, 1, true);
  pio_sm_config c = ws2812_program_get_default_config(offset);
  sm_config_set_sideset_pins(&c, pin);
  sm_config_set_out_shift(&c, false, true, 24);
  sm_config_set_fifo_join(&c, PIO_FIFO_JOIN_TX);
  sm_config_set_clkdiv(&c, (float)clock_get_hz(clk_sys) / 8000000.0f);
  pio_sm_init(led_pio, led_sm, offset, &c);
  pio_sm_set_enabled(led_pio, led_sm, true);
}
static void show(uint32_t rgb) {
  // The LED wants green, red, blue.
  uint32_t const grb = ((rgb & 0x00ff00) << 8) | ((rgb & 0xff0000) >> 8) | (rgb & 0xff);
  pio_sm_put(led_pio, led_sm, grb << 8);
}
#else
void status_led_init(void) {
  gpio_init(PICO_DEFAULT_LED_PIN);
  gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
}
static void show(uint32_t rgb) { gpio_put(PICO_DEFAULT_LED_PIN, rgb != 0); }
#endif

void status_led_set(uint32_t rgb) {
  static uint32_t last = 0xffffffff;
  if (rgb == last) return;
  last = rgb;
  show(rgb);
}
