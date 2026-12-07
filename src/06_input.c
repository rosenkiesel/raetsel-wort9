#include "06_input.h"

#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

static struct termios orig;
static int raw_on;

void input_restore(void)
{
    if (raw_on) {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig);
        raw_on = 0;
    }
}

void input_init(void)
{
    struct termios t;
    if (tcgetattr(STDIN_FILENO, &orig) != 0)
        return;
    t = orig;
    t.c_lflag &= ~(ICANON | ECHO);
    t.c_cc[VMIN] = 1;
    t.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &t) == 0)
        raw_on = 1;
    atexit(input_restore);
}

KeyEvent input_read(void)
{
    KeyEvent ev = { KEY_NONE, 0 };
    unsigned char c;
    if (read(STDIN_FILENO, &c, 1) != 1)
        return ev;
    if (c == 27) {
        unsigned char seq[2];
        if (read(STDIN_FILENO, &seq[0], 1) == 1 && seq[0] == '[' &&
            read(STDIN_FILENO, &seq[1], 1) == 1) {
            switch (seq[1]) {
            case 'A': ev.type = KEY_UP; break;
            case 'B': ev.type = KEY_DOWN; break;
            case 'C': ev.type = KEY_RIGHT; break;
            case 'D': ev.type = KEY_LEFT; break;
            default: break;
            }
        }
        return ev;
    }
    if (c >= '1' && c <= '8') {
        ev.type = KEY_DIGIT;
        ev.digit = c - '1';
    } else if (c == 'q' || c == 'Q') {
        ev.type = KEY_QUIT;
    }
    return ev;
}
