#include "midi.h"

static midi_packet_t pkt(uint8_t type, uint8_t a, uint8_t b, uint8_t c) {
  midi_packet_t const p = {{type, a, b, c}};
  return p;
}

static midi_packet_t end_sysex(midi_parser_t *p) {
  uint8_t b[3] = {0, 0, 0};
  for (int i = 0; i < p->n; i++) b[i] = p->buf[i];
  b[p->n] = 0xF7;
  midi_packet_t const out = pkt((uint8_t)(5 + p->n), b[0], b[1], b[2]);
  p->sysex = false;
  p->n = 0;
  return out;
}

int midi_parse(midi_parser_t *p, uint8_t byte, midi_packet_t out[2]) {
  int count = 0;

  if (byte >= 0xF8) { // clock, start, stop...: allowed anywhere, even inside SysEx
    if (byte == 0xF9 || byte == 0xFD) return 0; // undefined
    out[0] = pkt(0xF, byte, 0, 0);
    return 1;
  }

  if (byte & 0x80) {
    if (p->sysex) { // F7 ends it normally, any other status cuts it short
      out[count++] = end_sysex(p);
    }
    p->status = 0;
    p->n = 0;
    switch (byte) {
      case 0xF0: p->sysex = true; p->buf[p->n++] = byte; break;
      case 0xF1: case 0xF3: p->status = byte; p->need = 1; break;
      case 0xF2: p->status = byte; p->need = 2; break;
      case 0xF6: out[count++] = pkt(0x5, byte, 0, 0); break;
      case 0xF4: case 0xF5: case 0xF7: break;
      default:
        p->status = byte;
        p->need = ((byte & 0xE0) == 0xC0) ? 1 : 2; // Cn and Dn take one data byte
    }
    return count;
  }

  if (p->sysex) {
    p->buf[p->n++] = byte;
    if (p->n == 3) {
      out[0] = pkt(0x4, p->buf[0], p->buf[1], p->buf[2]);
      p->n = 0;
      return 1;
    }
    return 0;
  }

  if (!p->status) return 0; // data with no status: joined part-way through
  p->buf[p->n++] = byte;
  if (p->n < p->need) return 0;
  p->n = 0;
  uint8_t const d2 = p->need == 2 ? p->buf[1] : 0;
  if (p->status >= 0xF0) {
    out[0] = pkt(p->need == 2 ? 0x3 : 0x2, p->status, p->buf[0], d2);
    p->status = 0; // no running status for these
  } else {
    out[0] = pkt(p->status >> 4, p->status, p->buf[0], d2);
  }
  return 1;
}

int midi_packet_len(midi_packet_t const *p) {
  static uint8_t const len[16] = {0, 0, 2, 3, 3, 1, 2, 3, 3, 3, 3, 3, 2, 2, 3, 1};
  return len[p->b[0] & 0x0F];
}

bool midi_merge_ok(midi_merge_t *m, int src, midi_packet_t const *p, uint32_t now_ms, bool *close_first) {
  uint8_t const type = p->b[0] & 0x0F;
  *close_first = false;
  if (type == 0xF) return true;
  if (m->owner >= 0 && m->owner != src) {
    if (now_ms - m->last_ms < MERGE_TIMEOUT_MS) return false;
    *close_first = true;
    m->owner = -1;
  }
  m->last_ms = now_ms;
  if (type == 0x4) m->owner = (int8_t)src;
  else if (m->owner == src) m->owner = -1;
  return true;
}
