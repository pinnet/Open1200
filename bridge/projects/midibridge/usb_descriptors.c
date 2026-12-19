// How the bridge introduces itself over USB: one standard serial port (CDC ACM).
#include <string.h>
#include "pico/unique_id.h"
#include "tusb.h"

// Test IDs, fine for our own use. Anything sold needs its own (Raspberry Pi gives
// out product IDs for RP2040 and RP2350 products).
#define VID 0xCAFE
#define PID 0x4D31

enum { STR_LANG, STR_MAKER, STR_PRODUCT, STR_SERIAL, STR_COUNT };
enum { ITF_CDC, ITF_CDC_DATA, ITF_COUNT };
#define CONFIG_LEN (TUD_CONFIG_DESC_LEN + TUD_CDC_DESC_LEN)

static tusb_desc_device_t const device = {
  .bLength = sizeof(tusb_desc_device_t), .bDescriptorType = TUSB_DESC_DEVICE, .bcdUSB = 0x0200,
  .bDeviceClass = TUSB_CLASS_MISC, .bDeviceSubClass = MISC_SUBCLASS_COMMON, .bDeviceProtocol = MISC_PROTOCOL_IAD,
  .bMaxPacketSize0 = CFG_TUD_ENDPOINT0_SIZE, .idVendor = VID, .idProduct = PID, .bcdDevice = 0x0100,
  .iManufacturer = STR_MAKER, .iProduct = STR_PRODUCT, .iSerialNumber = STR_SERIAL, .bNumConfigurations = 1};

static uint8_t const config[] = {
  TUD_CONFIG_DESCRIPTOR(1, ITF_COUNT, 0, CONFIG_LEN, 0, 500),
  TUD_CDC_DESCRIPTOR(ITF_CDC, STR_PRODUCT, 0x81, 8, 0x02, 0x82, 64)};

uint8_t const *tud_descriptor_device_cb(void) { return (uint8_t const *)&device; }
uint8_t const *tud_descriptor_configuration_cb(uint8_t index) { (void)index; return config; }

uint16_t const *tud_descriptor_string_cb(uint8_t index, uint16_t langid) {
  static uint16_t out[33];
  (void)langid;
  if (index >= STR_COUNT) return NULL;
  size_t n = 1;
  if (index == STR_LANG) {
    out[1] = 0x0409;
  } else {
    char serial[2 * PICO_UNIQUE_BOARD_ID_SIZE_BYTES + 1];
    char const *s = index == STR_MAKER ? "Danny Arnold" : "THEA1200 MIDI Bridge";
    if (index == STR_SERIAL) {
      pico_get_unique_board_id_string(serial, sizeof serial);
      s = serial;
    }
    for (n = 0; s[n] && n < 32; n++) out[n + 1] = (uint8_t)s[n];
  }
  out[0] = (uint16_t)((TUSB_DESC_STRING << 8) | (2 * n + 2));
  return out;
}
