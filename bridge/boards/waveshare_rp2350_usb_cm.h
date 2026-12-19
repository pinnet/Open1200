// Waveshare RP2350-USB-CM: RP2350A, 2 MB flash, USB-C socket plus USB-C plug.
// The plug's data wires are swapped compared with the RP2350-USB-C and RP2350-USB-A
// (checked against Waveshare's RP2350-USB-CM schematic: D+ on GPIO13, D- on GPIO12).
#ifndef _BOARDS_WAVESHARE_RP2350_USB_CM_H
#define _BOARDS_WAVESHARE_RP2350_USB_CM_H

pico_board_cmake_set(PICO_PLATFORM, rp2350)

#define WAVESHARE_RP2350_USB_CM
#define PICO_RP2350A 1

#ifndef PICO_XOSC_STARTUP_DELAY_MULTIPLIER
#define PICO_XOSC_STARTUP_DELAY_MULTIPLIER 64
#endif

#ifndef PICO_DEFAULT_UART
#define PICO_DEFAULT_UART 0
#endif
#ifndef PICO_DEFAULT_UART_TX_PIN
#define PICO_DEFAULT_UART_TX_PIN 0
#endif
#ifndef PICO_DEFAULT_UART_RX_PIN
#define PICO_DEFAULT_UART_RX_PIN 1
#endif

#ifndef PICO_DEFAULT_WS2812_PIN
#define PICO_DEFAULT_WS2812_PIN 16
#endif

// The USB-C plug, driven by PIO.
#define BOARD_PLUG_DP_PIN 13
#define BOARD_PLUG_DM_PIN 12

#define PICO_BOOT_STAGE2_CHOOSE_W25Q080 1
#ifndef PICO_FLASH_SPI_CLKDIV
#define PICO_FLASH_SPI_CLKDIV 3
#endif
pico_board_cmake_set_default(PICO_FLASH_SIZE_BYTES, (2 * 1024 * 1024))
#ifndef PICO_FLASH_SIZE_BYTES
#define PICO_FLASH_SIZE_BYTES (2 * 1024 * 1024)
#endif

pico_board_cmake_set_default(PICO_RP2350_A2_SUPPORTED, 1)
#ifndef PICO_RP2350_A2_SUPPORTED
#define PICO_RP2350_A2_SUPPORTED 1
#endif

#endif
