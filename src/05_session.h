#ifndef SESSION_H
#define SESSION_H

#include "06_input.h"
#include "04_puzzle.h"

typedef struct {
    Puzzle puzzle;
    int cursor;
    int active;
    int trace[9];
    int trace_len;
    int done;
} Session;

void session_init(Session *s, const char *wordfile);
void session_key(Session *s, const KeyEvent *ev);

#endif
