cmake_minimum_required(VERSION 3.13)
include(../../cmake/common.cmake)
project(midibridge C CXX ASM)
pico_sdk_init()
include(${STATUS_LED_DIR}/status_led.cmake)

add_executable(midibridge main.c midi.c usb_descriptors.c)
target_include_directories(midibridge PRIVATE ${CMAKE_CURRENT_LIST_DIR})
set_source_files_properties(main.c midi.c usb_descriptors.c PROPERTIES COMPILE_OPTIONS "-Wall;-Wextra")
target_link_libraries(midibridge pico_stdlib pico_unique_id hardware_clocks hardware_irq hardware_uart tinyusb_device status_led)

# The Waveshare's USB-C plug talks to the synth, so it needs the USB host parts too.
if (PICO_BOARD STREQUAL "waveshare_rp2350_usb_cm")
  target_sources(midibridge PRIVATE synth_usb.c)
  set_source_files_properties(synth_usb.c PROPERTIES COMPILE_OPTIONS "-Wall;-Wextra")
  target_compile_definitions(midibridge PRIVATE SYNTH_USB=1)
  target_link_libraries(midibridge pico_multicore tinyusb_host tinyusb_pico_pio_usb)
endif ()

pico_enable_stdio_usb(midibridge 0)
pico_enable_stdio_uart(midibridge 0)
pico_add_extra_outputs(midibridge)
