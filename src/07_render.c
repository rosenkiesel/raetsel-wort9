#include "07_render.h"

#include <stdio.h>

static const char *state_color(int st)
{
    switch (st) {
    case 1: return "\033[93m";
    case 2: return "\033[92m";
    default: return "\033[90m";
    }
}

static int in_trace(const Session *s, int cell)
{
    for (int i = 0; i < s->trace_len; i++)
        if (s->trace[i] == cell)
            return 1;
    return 0;
}

void render(Session *s)
{
    printf("\033[H\033[2J");
    for (int mr = 0; mr < 9; mr++) {
        if (mr % 3 == 0 && mr > 0)
            printf("\n");
        for (int mc = 0; mc < 9; mc++) {
            if (mc % 3 == 0 && mc > 0)
                printf(" ");
            int cell = mr * 9 + mc;
            int blk = puzzle_block_of_meta(cell);
            if (blk == META_FREE) {
                if (cell == s->cursor)
                    printf("\033[7m   \033[0m");
                else
                    printf("   ");
                continue;
            }
            const char *ch = grid_char_at(&s->puzzle.blocks[blk], mr, mc);
            if (!ch[0])
                ch = " ";
            int w = puzzle_slot_of_block(&s->puzzle, blk);
            int st = w >= 0 ? s->puzzle.state[w] : 0;
            if (st == 1 && !in_trace(s, cell))
                st = 0;
            if (cell == s->cursor)
                printf("\033[7m%s %s \033[0m", state_color(st), ch);
            else
                printf("%s %s \033[0m", state_color(st), ch);
        }
        printf("\n");
    }
    printf("\n");
    for (int w = 0; w < NWORDS; w++) {
        printf("%s%d ", state_color(s->puzzle.state[w]), w + 1);
        for (int k = 0; k < WORD_LEN; k++)
            printf("%s", words_char(s->puzzle.words[w], k));
        printf("\033[0m\n");
    }
    printf("\nPfeiltasten: Cursor / Wort ablaufen | 1-8: Wort waehlen | q: Ende\n");
    int all = 1;
    for (int w = 0; w < NWORDS; w++)
        if (s->puzzle.state[w] != 2)
            all = 0;
    if (all)
        printf("Alle Woerter geloest!\n");
    fflush(stdout);
}
