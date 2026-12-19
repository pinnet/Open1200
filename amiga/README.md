# Amiga programs

`miditest` opens the Amiga's serial port at MIDI speed, plays a scale, then shows incoming MIDI. A ready-built copy is in [`stick/MIDI/Shared`](../stick/MIDI/Shared).

```
miditest [channel 1-16]
```

## Build

It compiles in Docker, with GCC for the Amiga. On Windows, start Docker Desktop and double-click `Build MIDI Test.cmd` (it uses a WSL distribution called Debian). On Linux:

```
bash tools/amiga.sh build miditest
```

The finished program goes in `amiga/Shared`.
