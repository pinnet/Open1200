# The bridge

Firmware that turns a small USB board into a MIDI interface for THEA1200. `Firmware/midibridge-cm.uf2` is ready to load; see [the setup guide](../docs/midi-setup.md).

Everything is compiled in Docker, so nothing else needs installing.

## Build

On Windows, start Docker Desktop, then double-click one of these. They use a WSL distribution called Debian; change the name inside if yours is different.

| File | Makes |
|---|---|
| `Build Hello.cmd` | `Firmware\hello-cm.uf2` |
| `Build MIDI Bridge.cmd` | `Firmware\midibridge-cm.uf2`, for the Waveshare |
| `Build MIDI Bridge for Pico.cmd` | `Firmware\midibridge-pico.uf2`, for an original Pico |
| `Test MIDI Bridge.cmd` | Nothing. Checks the MIDI code on the PC |
| `Play MIDI Bridge.cmd` | Nothing. Plays a scale through a connected board, then shows what comes back |

The first build also makes the toolchain image, which takes a few minutes.

On Linux: `bash tools/pico.sh build <project> <board>`. Boards are `cm` (Waveshare RP2350-USB-CM), `pico` and `pico2`.

## Put it on a board

1. Unplug everything from the board.
2. Hold BOOT and connect the board's USB **socket** to the PC. It appears as a drive.
3. Copy the `.uf2` file onto that drive. The board restarts by itself.

## Projects

### hello
Blinks, and appears as a USB serial port that says hello every second. It proves the board works, and shows whether THEA1200 recognises USB serial devices.

### midibridge
A USB serial port on one side and MIDI on the other.

- From THEA1200: goes to MIDI Out, and to the USB synth on the Waveshare's plug.
- To THEA1200: MIDI In and the USB synth, merged.

Waveshare light: blue = waiting for THEA1200, green = connected, purple = connected and synth found, white flash = MIDI passing. A Pico's LED is on when connected and blinks off for MIDI.

Tested on the Waveshare. The Pico and Pico 2 versions compile but haven't been tried on a board yet.

THEA1200 sees the port as `/dev/ttyACM0`.

## Connecting the Waveshare RP2350-USB-CM

- USB **socket** to THEA1200 (or the PC while testing).
- USB **plug** into the synth's USB-C socket.

**Never connect both ends to something that supplies power** (a PC, a charger, THEA1200). The schematic shows the 5 V pins of the two connectors joined directly, with nothing to protect either side.

The synth takes its power through the board, so from THEA1200's USB port.

The plug is wired as a device, with a fixed 1.5k pull-up (R10) on D+. An empty plug therefore looks occupied. The firmware works round that by checking for the synth every few seconds, so allow up to ten seconds after plugging one in. If it proves unreliable, removing R10 is the proper fix.

## 5-pin MIDI

Same pins on every board. Pin numbers are the DIN socket's.

- **MIDI Out:** 3V3 through 33 ohm to pin 4, GP0 through 10 ohm to pin 5, GND to pin 2.
- **MIDI In:** pin 4 through 220 ohm to H11L1 pin 1, DIN pin 5 to H11L1 pin 2, 1N4148 across H11L1 pins 1 and 2 (stripe to pin 1). H11L1 pin 6 to 3V3, pin 5 to GND, pin 4 to GP1 with 470 ohm up to 3V3. Leave DIN pin 2 unconnected.

## New project

Copy `projects/hello`, rename the folder, `hello.c` and the name inside `CMakeLists.txt`. The project name must match the folder.

## Versions

Pinned in `docker/Dockerfile`: Pico SDK 2.3.1, TinyUSB 0.21.0, Pico-PIO-USB 675543b, picotool 2.3.1. After changing one, run `bash tools/pico.sh image`.

The USB IDs in `midibridge/usb_descriptors.c` are test ones. A product needs its own.
