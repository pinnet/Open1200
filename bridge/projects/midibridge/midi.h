// MIDI byte streams to and from 4-byte USB MIDI packets, and merging two sources.
// Plain C with no Pico code in it, so test/run.sh can check it on a PC.
#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef struct { uint8_t b[4]; } midi_packet_t; // b[0] = packet type, b[1..3] = MIDI bytes

typedef struct {
  uint8_t status;  // current (running) status, 0 = none
  uint8_t need;    // data bytes the message takes
  uint8_t n;       // bytes collected in buf
  uint8_t buf[3];
  bool sysex;
} midi_parser_t;

// Feed one byte. Writes 0, 1 or 2 packets to out and returns how many.
int midi_parse(midi_parser_t *p, uint8_t byte, midi_packet_t out[2]);

// How many MIDI bytes a packet carries (0 = nothing to send).
int midi_packet_len(midi_packet_t const *p);

// Lets several sources share one output without one landing inside another's SysEx.
#define MERGE_TIMEOUT_MS 500
typedef struct {
  int8_t owner;       // source in the middle of a SysEx, -1 = none
  uint32_t last_ms;
} midi_merge_t;

// True if src may send this packet now. False means try the same packet again later.
// *close_first is set when an abandoned SysEx must be ended with F7 before it.
bool midi_merge_ok(midi_merge_t *m, int src, midi_packet_t const *p, uint32_t now_ms, bool *close_first);
