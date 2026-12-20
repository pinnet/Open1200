# MIDI on THEA1200

> **Before you start:** this comes from our own testing, on our own equipment. Yours may behave differently, so take care, back up your stick, and go ahead at your own risk.

## You need

- A THEA1200, ideally on firmware 1.0.5, and the USB stick you use for Workbench
- A **Waveshare RP2350-USB-CM** (USB-C socket on one end, USB-C plug on the other)
- A USB synth that is class compliant, which means it works without its own driver
- A USB cable from THEA1200 to the board's USB-C socket

**Never connect both ends of the board to something that supplies power**, such as a PC and THEA1200 together. Both ends share the same 5 V line. The one exception we've tested is in [Going wireless](#going-wireless).

## 1. Load the board

![The Waveshare RP2350-USB-CM: USB-C plug on the left, USB-C socket on the right, with the BOOT button above the RST button beside the socket](media/bridge-board.jpg)

*The plug end is on the left and the socket end on the right. BOOT is the upper of the two buttons beside the socket.*

1. Unplug everything from the board.
2. Hold **BOOT** and connect the board's **socket** end to a computer. It appears as a drive.
3. Copy [`bridge/Firmware/midibridge-cm.uf2`](../bridge/Firmware/midibridge-cm.uf2) onto it. The board restarts by itself.

On Windows you can check it now: plug the synth into the other end and run `bridge/Play MIDI Bridge.cmd`. It plays a scale, then shows what the synth sends back.

## 2. Prepare the stick

Make a backup of the stick first.

1. Start THEA1200's Workbench once with the stick in. That puts `thea1200_system.vhd` and `thea1200_work.vhd` on it.
2. On a computer, copy the contents of [`stick`](../stick) onto the stick, so you have `Programs` and `MIDI` folders.
3. **Copy** `thea1200_system.vhd` to `MIDI/system.vhd`, and `thea1200_work.vhd` to `MIDI/work.vhd`. Your originals stay as they are.

This makes a new entry called **MIDI Workbench**, separate from THEA1200's own Workbench.

## 3. Connect and play

1. With THEA1200 **off**, connect the board: socket end to THEA1200, plug end to the synth.
2. Turn it on. The board's light goes green, then purple when it finds the synth.
3. Start **MIDI Workbench**, open a Shell and type:

```
Shared:miditest 1
```

You should hear a scale on MIDI channel 1. Play the synth and its messages appear. Ctrl+C stops it.

## 4. OctaMED

1. Download [OctaMED SoundStudio 1.03c](https://aminet.net/package/mus/edit/OctamedSS1.03c) from Aminet.
2. Unpack it, and put its `Soundstudio` folder in `MIDI/Shared` on the stick.
3. In MIDI Workbench, open a Shell and type `Execute Shared:octamed`.
4. Switch on **MIDI Active** in the MIDI menu.
5. Open `Shared:Songs/fm1-test.mid` and play it.

Always start OctaMED this way, rather than from its own icon. The launcher starts ARexx first, and tells OctaMED where to find its second floppy, `OctaMED_Soundstudio2`.

**Give OctaMED its own screen.** In its **Settings > Screen** menu, switch off **Like WB** and choose **PAL: High Res** as the screen mode. **Then save the settings from the Settings menu**, or OctaMED will go back to its old screen the next time you start it. Everything fits, as it was designed for that size, and the music keeps time. On a laced screen, redrawing the pattern can make a song skip ahead. Workbench can stay in its usual mode.

No sound? In **Instr > Set Properties**, check **MIDICh** is 1 and **Vol** is 64.

## Going wireless

A [CME WIDI Uhost](https://www.cme-pro.com/widi-uhost/) in place of the synth sends the MIDI over Bluetooth. THEA1200 has played Ableton Live this way.

1. With everything off, connect the board: socket end to THEA1200, plug end to the Uhost.
2. Power THEA1200 and the Uhost **from the same USB battery bank**. The Uhost needs its own power here, through its power port.
3. Pair your computer with the Uhost, and choose it as a MIDI input in your music software. CME's page covers pairing.

![The board plugged into the Uhost's USB Host/Device port, with one cable in the board's socket and another in the Uhost's USB Power port](media/bridge-board-widi-uhost.jpg)

*The board plugs into the Uhost's **USB Host/Device** port. The cable in the board's socket goes to THEA1200, and the one in **USB Power** goes to the battery bank.*

**Use one battery bank for both.** The board joins the 5 V line at both ends and has no protection of its own, so two separate power supplies could damage your equipment. Two supplies can also have different ideas of 0 V, even when both say 5 V. Wikipedia explains why under [Floating ground](https://en.wikipedia.org/wiki/Floating_ground).

**Don't charge the battery bank while you're using it.** Its charger would bring a mains power supply back into the setup.

Tested from THEA1200 to the computer. The other direction hasn't been tried yet.

## The light

| Colour | Meaning |
|---|---|
| Blue | Waiting for THEA1200 |
| Green | Connected to THEA1200 |
| Purple | Connected, and the synth is found |
| White flash | MIDI passing through |

## If it stays silent

- **Leave the port setting in the config file.** The emulator only opens the port as it starts, so choosing it in the F10 menu has no effect.
- **Connect the board before starting MIDI Workbench.** If you unplug it, restart.
- **Change settings in the file rather than THEA1200's menu**, which can replace this entry's config with a standard one.
