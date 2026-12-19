// A USB MIDI synth on the Waveshare's USB-C plug. Runs on the second core.
#pragma once
#include <stdbool.h>
#include "midi.h"

void synth_usb_start(void);
bool synth_usb_ready(void);
void synth_usb_send(midi_packet_t const *p);  // never waits; dropped if there's no synth
bool synth_usb_peek(midi_packet_t *p);        // next packet from the synth
void synth_usb_pop(void);
