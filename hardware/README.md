# MIDI interface board

A board around a Raspberry Pi Pico: 1 MIDI In, 1 Thru and 3 Outs, all 3.5 mm TRS Type A. THEA1200 sees it as a USB serial port. Firmware is `midibridge` in [`bridge`](../bridge).

**Status: a design, not yet built.** The USB link it relies on works on a real THEA1200, but this board has never been made. Please treat it as a prototype.

## Versions

| Folder | Version |
|---|---|
| `through-hole` | Schematic only, for hand soldering. The Pico plugs into headers |
| `compact` | **The current one.** 65 x 43.5 mm, surface mount, tracks done, takes either type of jack |

The circuit is the same in both. JLCPCB order numbers are in `compact/jlcpcb` and in each part's LCSC field.

## Parts (through-hole version)

| Ref | Part | Qty |
|---|---|---|
| A1 | Raspberry Pi Pico (original, RP2040), plus two 20-way headers and sockets | 1 |
| U1 | H11L1 optocoupler, DIP-6 | 1 |
| U2 | 74AHCT125 quad buffer, DIP-14 | 1 |
| J1 to J5 | 3.5 mm stereo jack, plastic body, CUI SJ1-3523N | 5 |
| D1 | 1N4148 | 1 |
| D2 | 3 mm LED | 1 |
| R1, R4 to R11 | 220 ohm | 9 |
| R2 | 470 ohm | 1 |
| R3 | 10k | 1 |
| R12 | 1k | 1 |
| C1, C2 | 100 nF ceramic | 2 |
| C3 | 10 uF electrolytic, 10 V or more | 1 |

Resistors are 0.25 W. A 74HCT125 also works for U2. **A plain 74HC125 does not**: at 5 V it may not read the Pico's 3.3 V signals.

## Why it's drawn this way

- **5 V outputs with 220 ohm resistors** are the classic MIDI circuit, and the buffer comes in a hand-solderable DIP package. U2 also turns the Pico's 3.3 V into 5 V.
- **Thru comes straight from the optocoupler**, so it needs power but no firmware.
- **U1 must be an H11L1**, not an H11L2 or H11L3. It has a Schmitt trigger inside and switches in 4 us or less, against MIDI's 32 us per bit (31250 baud). The L2 and L3 can need 10 mA and 5 mA to switch on, and MIDI only supplies about 5 mA.
- **R3** stops the outputs sending rubbish while the Pico starts.
- **J1's sleeve is unconnected on purpose**, to prevent hum loops. Don't join it to ground in the layout.

## Layout notes

- Put the Pico's USB socket at a board edge.
- C1 next to U1, C2 next to U2.
- Keep the ground pour away from J1, R1, D1 and U1 pins 1 and 2.

### Surface mount

- The Pico isn't in the JLCPCB list. Solder it on after the boards arrive. Use an original Pico without headers (a Pico 2 also fits, with its own firmware).
- Keep tracks and vias out from under the Pico, because it has bare test pads underneath.
- The jacks are 4-pole, so the sleeve touches two pads, R2 and S. On the outputs both go to ground. On J1 **both** stay unconnected.
- The 220 ohm resistors are 0805, not 0603. Plugging in a lead can briefly short 5 V to ground through one, which is 0.11 W, and a 0603 is only rated for 0.1 W.

## Compact board (`compact`)

- 65 x 43.5 mm, 2 layers, two M2.5 holes. All copper is at least 1.5 mm from the edge, in case the cutting drifts. KiCad enforces this. Jacks along the front 12.25 mm apart, left to right: In, Thru, Out 1, Out 2, Out 3. Pico USB socket on the right.
- The jack noses stick out 2 mm past the front edge, and the Pico's USB socket sits in a 14 mm wide notch in the right edge. A case needs an opening there.
- **Each jack position takes either type.** PJ-320D surface mount (LCSC C95562, or C431535) uses the top pads. PJ-320A 4-pin through hole (LCSC C18185602, or C2884926) uses the slots. Fit one or the other.
- Upload files are in `jlcpcb`. Choose the parts list that matches the jacks.
- Ground is poured on both sides, except around the isolated MIDI In parts in the front left corner. Keep it that way.
- The Pico footprint has its solder paste removed because the Pico is fitted by hand. KiCad warns that it differs from the library; don't update it.

Check before ordering:

- The combined jack footprint was made from KiCad's PJ-320D footprint and a widely used PJ-320A keyboard footprint. Try both jacks on a 1:1 paper print first.
- JLCPCB's preview may show the jacks or U1 turned or off-centre. Correct them there.
