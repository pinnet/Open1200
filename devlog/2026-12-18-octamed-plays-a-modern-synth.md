# OctaMED on THEA1200 is playing a modern USB synth

*18 December 2026*

[![Video: OctaMED on THEA1200 playing an M-VAVE FM-1](media/octamed-fm1.jpg)](https://youtube.com/shorts/rqtjeBRqzbU)

*Watch the synth's keys light up. Nobody is touching them: that's OctaMED.*

Back in the day, I made all my music with a tracker on an Amiga 1200. Tonight, OctaMED SoundStudio, a tracker from 1997, sequenced an M-VAVE FM-1 from THEA1200, Retro Games' full-size A1200. MIDI runs in both directions, and the firmware is the stock 1.0.0.

## The idea

THEA1200 runs Linux underneath, with an Amiga emulator on top. The emulator's settings have a MIDI menu, but on my machine it was empty. The list of USB drivers explained why: there wasn't one for USB MIDI.

There was one for **USB serial** devices, though. And on a real Amiga, MIDI always came through the serial port. Those 90s MIDI interfaces were little boxes that plugged into it.

So the plan became: build a modern version of that little box.

## The bridge

```
OctaMED > Amiga serial port > USB serial > bridge board > USB MIDI > FM-1
```

The board is a Waveshare RP2350-USB-CM, about the size of a USB stick, with a USB-C socket on one end and a plug on the other. It does two jobs at once:

- **To THEA1200**, it's an ordinary USB serial port.
- **To the synth**, it's the computer, so it can talk to a class-compliant USB MIDI device.

In between, it turns a stream of serial MIDI bytes into USB MIDI messages, and back again. The light on the board shows what's going on: green for connected, purple when it finds a synth, and white flashes as the notes go through.

## The puzzle

The board worked with a PC first time, both ways. On THEA1200, the port showed up in the menu and I could select it, but no notes came out.

The answer was in the emulator's source code: it only opens the serial port **as it starts**. Choosing one later, from the menu, is remembered but never opened. One line in the config file on the USB stick fixed it:

```ini
serial_port=/dev/ttyACM0
```

After that, the test program played a scale on the FM-1. Then I played the FM-1, and the notes appeared on the Workbench screen. It's alive!

## Can it keep time?

That's the question that matters for playing live. The video has a metronome running at 120 BPM, so I measured it from the recording. The synth's notes land about **12 to 20 milliseconds after each click, from start to finish**. That includes the sound's own attack, and it varies by only about 5 milliseconds either way.

It's one short test with one simple part, but it's a very good start.

**Update, 19 December:** with more use, OctaMED has turned out to be patchy on THEA1200. It can stutter or drop notes, and its menus don't always appear over its windows. We're looking into why.

**Update, 20 December:** firmware 1.0.5 looks like the answer. With a fresh USB stick and the same setup, our first tests played with no dropouts or short notes. The screen is still a little slow to redraw, but much better than it was.

The finishing touch was giving OctaMED its own PAL High Res screen. On a laced one, songs skipped ahead, but played properly whenever a menu was open. That was the clue: OctaMED can't redraw the pattern while a menu is up, so the redrawing was holding up the music. On the size of screen it was made for, it feels like the old days.

[![Video: OctaMED on its own PAL High Res screen, playing two FM-1s from THEA1200](media/octamed-pal-two-synths.jpg)](https://youtube.com/shorts/A7B0a4jWoBc)

*OctaMED on its PAL High Res screen, playing two FM-1s at once. The small black box is the WIDI Uhost, plugged into the bridge board.*

## Tips if you have a THEA1200

Want to try it? [The setup guide](../docs/midi-setup.md) has every step.

- **Run Workbench at full speed.** `cpu_speed=max` in the config made the desktop noticeably snappier.
- **Connect the board before you switch on**, so the port is there when the emulator starts.
- **Don't connect both ends of this board to something that supplies power**, such as a PC and THEA1200 together. Both ends share the same 5 V line.
- **OctaMED SoundStudio 1.03c is freeware**, and it's [on Aminet](https://aminet.net/package/mus/edit/OctamedSS1.03c). Switch on **MIDI Active** in the MIDI menu, and give your instrument a MIDI channel and some volume.

## What's next

- A second FM-1, on its own channel.
- A proper MIDI interface board, with In, Thru and three Outs on 3.5 mm jacks, built around a Raspberry Pi Pico. [The design is in this repo.](../hardware) It's laid out and ready for a first prototype.
- Taking it on stage, as part of a live set with no laptop.

## Thanks

To Teijo Kinnunen and RBF Software for OctaMED, to the Amiberry team for an emulator with source code you can read, and to the Pico SDK, TinyUSB and Pico-PIO-USB projects that the bridge is built on. I built this with Claude, Anthropic's AI assistant.

*This is a personal project. It isn't connected with or endorsed by Retro Games Ltd, M-VAVE or Waveshare.*
