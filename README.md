# Open1200

> **Before you start:** this comes from our own testing, on our own equipment. Yours may behave differently, so take care, back up your stick, and go ahead at your own risk.

Making the most of [THEA1200](https://retrogames.biz/support/thea1200/), Retro Games' full-size Amiga 1200.

Everything here works **from a USB stick, on the standard firmware**. Your machine stays exactly as it came.

[![Video: OctaMED on THEA1200 playing an M-VAVE FM-1](devlog/media/octamed-fm1.jpg)](https://youtube.com/shorts/rqtjeBRqzbU)

*The eureka moment: OctaMED on THEA1200 playing a modern USB synth. [Watch it](https://youtube.com/shorts/rqtjeBRqzbU), or [read how it happened](devlog/2026-12-18-octamed-plays-a-modern-synth.md).*

## First feature: MIDI

THEA1200 can play and record MIDI, in both directions, through a small USB board. Amiga software sees it as a MIDI interface on the serial port, just like the ones from the 90s.

**Use firmware 1.0.5.** On 1.0.0, OctaMED could stutter and drop notes. On 1.0.5, our first tests played with no dropouts. Give OctaMED [its own PAL High Res screen](docs/midi-setup.md#4-octamed) for the best results. Retro Games says the upgrade can't be reversed.

**[Set it up](docs/midi-setup.md)**

## What's here

| Folder | What it is |
|---|---|
| [`stick`](stick) | Files for your THEA1200 USB stick |
| [`bridge`](bridge) | Firmware for the USB board, ready to load, with its source |
| [`amiga`](amiga) | `miditest`, a small Amiga program that checks MIDI, with its source |
| [`hardware`](hardware) | A MIDI interface board: In, Thru and three Outs. A design, ready for its first prototype |
| [`devlog`](devlog) | The story so far |

## Tested with

THEA1200 firmware 1.0.5 and 1.0.0, a Waveshare RP2350-USB-CM, an M-VAVE FM-1 and OctaMED SoundStudio 1.03c. A [CME WIDI Uhost](https://www.cme-pro.com/widi-uhost/) also works, sending MIDI [over Bluetooth](docs/midi-setup.md#going-wireless) to Ableton Live. If you try something else, please open an issue and say how it went.

## Where it's going

Ideas are in [docs/ideas.md](docs/ideas.md). Suggestions are welcome.

## Join in

**Vibe coding welcomed here.** Build things with AI, by hand, or a bit of both. Tell us how you tested it, and on which firmware version.

## Licence

[MIT](LICENSE). Some parts are built on other people's work, listed in [THIRD-PARTY.md](THIRD-PARTY.md).

The Amiga ROMs, Workbench and OctaMED aren't included. You use the copies that came with your THEA1200, and download OctaMED from Aminet.

*A personal project by Danny Arnold, built with Claude, Anthropic's AI assistant. It isn't connected with or endorsed by Retro Games Ltd, or the owners of the Amiga name.*
