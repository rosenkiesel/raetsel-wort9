#include "session.h"

#include <stdlib.h>
#include <string.h>

static int meta_free(int cell)
{
    return puzzle_block_of_meta(cell) == META_FREE;
}

static int in_trace(const Session *s, int cell)
{
    for (int i = 0; i < s->trace_len; i++)
        if (s->trace[i] == cell)
            return 1;
    return 0;
}

static void move_cursor(Session *s, int dmr, int dmc)
{
    int mr = s->cursor / 9 + dmr;
    int mc = s->cursor % 9 + dmc;
    if (mr < 0 || mr >= 9 || mc < 0 || mc >= 9)
        return;
    int cell = mr * 9 + mc;
    if (meta_free(cell))
        return;
    s->cursor = cell;
}

static void fail_trace(Session *s)
{
    if (s->active >= 0)
        s->puzzle.state[s->active] = 0;
    s->active = -1;
    s->trace_len = 0;
}

static void start_trace(Session *s, int w)
{
    if (s->puzzle.state[w] == 2)
        return;
    int blk = puzzle_block_of_meta(s->cursor);
    int local = (s->cursor / 9 % 3) * 3 + (s->cursor % 9) % 3;
    if (s->puzzle.blocks[blk].word != w)
        return;
    char c0[5];
    words_utf8_char_at(s->puzzle.words[w], 0, c0);
    if (strcmp(s->puzzle.blocks[blk].letters[local], c0) != 0)
        return;
    s->active = w;
    s->puzzle.state[w] = 1;
    s->trace[0] = s->cursor;
    s->trace_len = 1;
}

static void extend_trace(Session *s, int dmr, int dmc)
{
    int last = s->trace[s->trace_len - 1];
    int mr = last / 9 + dmr;
    int mc = last % 9 + dmc;
    if (mr < 0 || mr >= 9 || mc < 0 || mc >= 9) {
        fail_trace(s);
        return;
    }
    int cell = mr * 9 + mc;
    if (meta_free(cell) || puzzle_block_of_meta(cell) != puzzle_block_of_meta(last)) {
        fail_trace(s);
        return;
    }
    int local = (mr % 3) * 3 + (mc % 3);
    char want[5];
    words_utf8_char_at(s->puzzle.words[s->active], s->trace_len, want);
    if (strcmp(s->puzzle.blocks[puzzle_block_of_meta(cell)].letters[local], want) != 0) {
        fail_trace(s);
        return;
    }
    if (in_trace(s, cell)) {
        fail_trace(s);
        return;
    }
    s->trace[s->trace_len++] = cell;
    s->cursor = cell;
    if (s->trace_len == 9) {
        s->puzzle.state[s->active] = 2;
        s->active = -1;
        s->trace_len = 0;
        int all = 1;
        for (int w = 0; w < NWORDS; w++)
            if (s->puzzle.state[w] != 2)
                all = 0;
        if (all)
            s->done = 1;
    }
}

void session_init(Session *s, const char *wordfile)
{
    puzzle_init(&s->puzzle, wordfile);
    s->cursor = 0;
    s->active = -1;
    s->trace_len = 0;
    s->done = 0;
}

void session_key(Session *s, const KeyEvent *ev)
{
    int dmr = 0, dmc = 0;
    switch (ev->type) {
    case KEY_UP: dmr = -1; break;
    case KEY_DOWN: dmr = 1; break;
    case KEY_LEFT: dmc = -1; break;
    case KEY_RIGHT: dmc = 1; break;
    default: break;
    }
    if (dmr || dmc) {
        if (s->active >= 0)
            extend_trace(s, dmr, dmc);
        else
            move_cursor(s, dmr, dmc);
        return;
    }
    if (ev->type == KEY_DIGIT && s->active < 0)
        start_trace(s, ev->digit);
    else if (ev->type == KEY_QUIT)
        s->done = 1;
}
