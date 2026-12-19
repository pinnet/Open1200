#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "midi.h"

static int failed;

// Parse in, rebuild the bytes from the packets, compare with want.
static void check(char const *name, uint8_t const *in, size_t n, uint8_t const *want, size_t wn) {
  midi_parser_t p = {0};
  uint8_t got[256];
  size_t g = 0;
  for (size_t i = 0; i < n; i++) {
    midi_packet_t out[2];
    int const c = midi_parse(&p, in[i], out);
    for (int k = 0; k < c; k++)
      for (int j = 0; j < midi_packet_len(&out[k]); j++) got[g++] = out[k].b[1 + j];
  }
  bool const ok = g == wn && !memcmp(got, want, wn);
  printf("%s  %s\n", ok ? "pass" : "FAIL", name);
  failed += !ok;
}
static void expect(char const *name, bool ok) {
  printf("%s  %s\n", ok ? "pass" : "FAIL", name);
  failed += !ok;
}
#define B(...) (uint8_t const[]){__VA_ARGS__}, sizeof((uint8_t const[]){__VA_ARGS__})

int main(void) {
  check("note on", B(0x90, 60, 100), B(0x90, 60, 100));
  check("running status is written out in full", B(0x90, 60, 100, 62, 100), B(0x90, 60, 100, 0x90, 62, 100));
  check("program change and pressure take one byte", B(0xC1, 5, 6, 0xD1, 7), B(0xC1, 5, 0xC1, 6, 0xD1, 7));
  check("clock in the middle of a note goes first", B(0x90, 60, 0xF8, 100), B(0xF8, 0x90, 60, 100));
  check("clock does not cancel running status", B(0x90, 1, 2, 0xF8, 3, 4), B(0x90, 1, 2, 0xF8, 0x90, 3, 4));
  check("stray data at the start is ignored", B(1, 2, 3, 0x80, 60, 0), B(0x80, 60, 0));
  check("song position, then no running status", B(0xF2, 1, 2, 3, 4), B(0xF2, 1, 2));
  check("SysEx, 1 byte left over", B(0xF0, 1, 2, 3, 0xF7), B(0xF0, 1, 2, 3, 0xF7));
  check("SysEx, 2 bytes left over", B(0xF0, 1, 2, 3, 4, 0xF7), B(0xF0, 1, 2, 3, 4, 0xF7));
  check("SysEx, exact fit", B(0xF0, 1, 2, 0xF7), B(0xF0, 1, 2, 0xF7));
  check("empty SysEx", B(0xF0, 0xF7), B(0xF0, 0xF7));
  check("clock inside SysEx", B(0xF0, 1, 0xF8, 2, 0xF7), B(0xF8, 0xF0, 1, 2, 0xF7));
  check("SysEx cut short by a note is closed", B(0xF0, 1, 0x90, 60, 100), B(0xF0, 1, 0xF7, 0x90, 60, 100));
  check("undefined bytes are dropped", B(0xF4, 0xF9, 0xFD, 0xF5, 0xF7), (uint8_t const *)"", 0);

  midi_merge_t m = {.owner = -1};
  bool close;
  midi_packet_t const start = {{4, 0xF0, 1, 2}}, end = {{5, 0xF7, 0, 0}}, note = {{9, 0x90, 60, 100}}, clock = {{15, 0xF8, 0, 0}};
  expect("merge: note passes", midi_merge_ok(&m, 0, &note, 0, &close) && !close);
  expect("merge: SysEx starts", midi_merge_ok(&m, 0, &start, 10, &close) && !close);
  expect("merge: other source waits", !midi_merge_ok(&m, 1, &note, 20, &close));
  expect("merge: other source's clock passes", midi_merge_ok(&m, 1, &clock, 20, &close) && !close);
  expect("merge: SysEx ends", midi_merge_ok(&m, 0, &end, 30, &close) && !close);
  expect("merge: other source goes", midi_merge_ok(&m, 1, &note, 31, &close) && !close);
  midi_merge_ok(&m, 0, &start, 100, &close);
  expect("merge: abandoned SysEx is closed", midi_merge_ok(&m, 1, &note, 700, &close) && close);

  // Random bytes must never break the parser or produce a bad packet.
  midi_parser_t p = {0};
  bool ok = true;
  srand(1);
  for (int i = 0; i < 1000000; i++) {
    midi_packet_t out[2];
    int const c = midi_parse(&p, (uint8_t)rand(), out);
    ok = ok && c >= 0 && c <= 2 && p.n < 3;
    for (int k = 0; k < c; k++) ok = ok && midi_packet_len(&out[k]) > 0;
  }
  expect("one million random bytes", ok);
  if (failed) printf("%d FAILED\n", failed);
  return failed ? 1 : 0;
}
