# Copy this folder to start a new project, then change NAME to the new folder name.
NAME = miditest
CC = m68k-amigaos-gcc
CFLAGS = -m68020 -O2 -Wall -Wextra -noixemul

build/$(NAME): $(wildcard *.c) $(wildcard *.h) Makefile
	@mkdir -p build
	$(CC) $(CFLAGS) -s -o $@ $(wildcard *.c)

.PHONY: clean
clean:
	rm -rf build
