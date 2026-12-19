/* MIDI over the Amiga serial port: 31250 baud, 8N1.
   miditest [channel 1-16]   plays a C major scale, then lists incoming MIDI. Ctrl-C stops it. */
#include <stdio.h>
#include <stdlib.h>
#include <exec/memory.h>
#include <exec/io.h>
#include <devices/serial.h>
#include <dos/dos.h>
#include <proto/exec.h>
#include <proto/dos.h>

static struct IOExtSer *ser;

static int stopped(void)
{
    return (SetSignal(0, SIGBREAKF_CTRL_C) & SIGBREAKF_CTRL_C) != 0;
}

static int send3(UBYTE a, UBYTE b, UBYTE c)
{
    UBYTE msg[3];
    msg[0] = a; msg[1] = b; msg[2] = c;
    ser->IOSer.io_Command = CMD_WRITE;
    ser->IOSer.io_Data = msg;
    ser->IOSer.io_Length = 3;
    return DoIO((struct IORequest *)ser) == 0;
}

static void play(UBYTE ch)
{
    static const UBYTE scale[] = { 60, 62, 64, 65, 67, 69, 71, 72 };
    unsigned i;

    for (i = 0; i < sizeof(scale) && !stopped(); i++) {
        printf("Note %u\n", (unsigned)scale[i]);
        if (!send3(0x90 | ch, scale[i], 100))
            printf("  send failed\n");
        Delay(15);                              /* 0.3 s: 50 ticks a second */
        send3(0x80 | ch, scale[i], 0);
    }
}

/* Printing is far slower than MIDI. So: empty the serial port on every pass, show only
   a few messages, and count the rest. The display then never falls behind the music. */
#define SHOW_PER_PASS 3

static ULONG shown, hidden, clocks, total, errors, most_waiting;

static void got_byte(UBYTE c, unsigned *room)
{
    static UBYTE msg[3];
    static unsigned len, need;

    total++;
    if (c >= 0xF8) {                            /* clock and active sensing */
        clocks++;
        return;
    }
    if (c & 0x80) {
        msg[0] = c;
        len = 1;
        need = c >= 0xF0 ? 0 : (c & 0xE0) == 0xC0 ? 2 : 3;
        return;
    }
    if (need == 0)                              /* inside SysEx, or no status byte yet */
        return;
    msg[len++] = c;
    if (len < need)
        return;
    len = 1;                                    /* the next one may reuse the status byte */
    if (*room == 0) {
        hidden++;
        return;
    }
    (*room)--;
    shown++;
    if (need == 2)
        printf("%02X %02X\n", (unsigned)msg[0], (unsigned)msg[1]);
    else
        printf("%02X %02X %02X\n", (unsigned)msg[0], (unsigned)msg[1], (unsigned)msg[2]);
}

static void listen(void)
{
    static UBYTE buf[4096];
    ULONG n, i, last_total = 0;
    unsigned room, passes = 0;

    printf("Listening. Play something, or press Ctrl-C to stop.\n");
    while (!stopped()) {
        room = SHOW_PER_PASS;
        ser->IOSer.io_Command = SDCMD_QUERY;
        if (DoIO((struct IORequest *)ser) == 0 && ser->IOSer.io_Actual > 0) {
            n = ser->IOSer.io_Actual;
            if (n > most_waiting)
                most_waiting = n;
            if (n > sizeof(buf))
                n = sizeof(buf);
            ser->IOSer.io_Command = CMD_READ;
            ser->IOSer.io_Data = buf;
            ser->IOSer.io_Length = n;
            if (DoIO((struct IORequest *)ser) == 0) {
                for (i = 0; i < n; i++)
                    got_byte(buf[i], &room);
            } else {
                errors++;
                ser->IOSer.io_Command = CMD_CLEAR;
                DoIO((struct IORequest *)ser);
            }
        }
        if (++passes >= 50) {                   /* about once a second, if anything came in */
            passes = 0;
            if (total != last_total) {
                printf("-- %lu bytes in the last second or so\n", (unsigned long)(total - last_total));
                last_total = total;
            }
        }
        fflush(stdout);
        Delay(1);
    }
    printf("\nStopped. %lu bytes, %lu of them clock. Messages: %lu shown, %lu not shown.\n",
           (unsigned long)total, (unsigned long)clocks, (unsigned long)shown, (unsigned long)hidden);
    printf("Most waiting at once: %lu bytes. Serial errors: %lu.\n",
           (unsigned long)most_waiting, (unsigned long)errors);
}

int main(int argc, char **argv)
{
    struct MsgPort *port;
    int ch = argc > 1 ? atoi(argv[1]) : 1;
    int rc = RETURN_FAIL;

    if (ch < 1 || ch > 16) {
        printf("Usage: miditest [channel 1-16]\n");
        return RETURN_WARN;
    }
    port = CreateMsgPort();
    if (port) {
        ser = (struct IOExtSer *)CreateIORequest(port, sizeof(*ser));
        if (ser) {
            ser->io_SerFlags = SERF_XDISABLED;  /* MIDI bytes must not act as flow control */
            if (OpenDevice("serial.device", 0, (struct IORequest *)ser, 0) == 0) {
                ser->IOSer.io_Command = SDCMD_SETPARAMS;
                ser->io_Baud = 31250;
                ser->io_ReadLen = 8;
                ser->io_WriteLen = 8;
                ser->io_StopBits = 1;
                ser->io_RBufLen = 4096;
                ser->io_SerFlags = SERF_XDISABLED | SERF_RAD_BOOGIE;
                if (DoIO((struct IORequest *)ser) == 0) {
                    printf("Serial port open at MIDI speed, channel %d.\n", ch);
                    play((UBYTE)(ch - 1));
                    listen();
                    rc = RETURN_OK;
                } else
                    printf("serial.device refused MIDI speed.\n");
                CloseDevice((struct IORequest *)ser);
            } else
                printf("Can't open serial.device. Is something else using it?\n");
            DeleteIORequest((struct IORequest *)ser);
        }
        DeleteMsgPort(port);
    }
    return rc;
}
