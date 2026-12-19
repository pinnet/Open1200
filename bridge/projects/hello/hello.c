// Proves the toolchain and the board: blinks, and appears as a USB serial port
// that says hello every second and echoes what you type.
#include <stdio.h>
#include "pico/stdlib.h"
#include "status_led.h"

int main(void) {
  stdio_init_all();
  status_led_init();
  absolute_time_t next = get_absolute_time();
  unsigned count = 0;
  while (true) {
    int const c = getchar_timeout_us(1000);
    if (c != PICO_ERROR_TIMEOUT) putchar(c);
    if (time_reached(next)) {
      next = make_timeout_time_ms(1000);
      count++;
      status_led_set((count & 1) ? LED_RGB(0, 24, 0) : 0);
      printf("Hello from %s, %u\r\n", PICO_BOARD, count);
    }
  }
}
