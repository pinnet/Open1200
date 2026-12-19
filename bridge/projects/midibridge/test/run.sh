#!/bin/sh
# Checks the MIDI parsing and merging on the PC, with no board.
set -e
cd "$(dirname "$0")"
mkdir -p ../build/test
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined -I.. test_midi.c ../midi.c -o ../build/test/test_midi
../build/test/test_midi
