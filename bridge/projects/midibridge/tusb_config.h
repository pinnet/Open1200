#pragma once
#ifndef SYNTH_USB
#define SYNTH_USB 0
#endif

// Port 0: the normal USB connector, a serial port to the THEA1200.
#define CFG_TUD_ENABLED        1
#define CFG_TUD_ENDPOINT0_SIZE 64
#define CFG_TUD_CDC            1
#define CFG_TUD_CDC_RX_BUFSIZE 64
#define CFG_TUD_CDC_TX_BUFSIZE 256

// Port 1: the Waveshare's USB-C plug, where the synth goes.
#define CFG_TUH_ENABLED              SYNTH_USB
#define CFG_TUH_RPI_PIO_USB          SYNTH_USB
#define CFG_TUH_ENUMERATION_BUFSIZE  1024
#define CFG_TUH_HUB                  0
#define CFG_TUH_DEVICE_MAX           1
#define CFG_TUH_MIDI                 1
#define CFG_TUH_MIDI_RX_BUFSIZE      256
#define CFG_TUH_MIDI_TX_BUFSIZE      256
#define CFG_TUH_MIDI_STREAM_API      0
