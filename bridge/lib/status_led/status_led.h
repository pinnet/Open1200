// One status light on every board: RGB on the Waveshare, a plain LED on a Pico
// (any colour other than 0 means on).
#pragma once
#include <stdint.h>
#define LED_RGB(r, g, b) (((uint32_t)(r) << 16) | ((uint32_t)(g) << 8) | (uint32_t)(b))
void status_led_init(void);       // call after the clock speed is set
void status_led_set(uint32_t rgb); // cheap to call often, only sends changes
