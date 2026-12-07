#include "04_puzzle.h"

#include "00_custom_error.h"
#include "02_paths.h"

#include <stdlib.h>

int puzzle_block_of_meta(int cell)
{
    int mr = cell / 9;
    int mc = cell % 9;
    return (mr / 3) * 3 + (mc / 3);
}

int puzzle_slot_of_block(const Puzzle *p, int blk)
{
    int data = p->blocks[blk].wordIdx;
    for (int w = 0; w < NWORDS; w++)
        if (p->words[w] == data)
            return w;
    return -1;
}

void puzzle_init(Puzzle *p, const char *wordfile)
{
    int n = words_load(wordfile);
    MY_ASSERT(n >= NWORDS, "not enough 9-letter words in word list");
    words_pick(p->words, NWORDS);
    for (int i = 1; i < NWORDS; i++) {
        int v = p->words[i];
        int j = i - 1;
        while (j >= 0 && words_cmp(p->words[j], v) > 0) {
            p->words[j + 1] = p->words[j];
            j--;
        }
        p->words[j + 1] = v;
    }

    for (int i = 0; i < 9; i++)
        grid_clear(&p->blocks[i]);
    for (int w = 0; w < NWORDS; w++)
        p->state[w] = 0;

    int cells[NWORDS];
    int nc = 0;
    for (int cell = 0; cell < 9; cell++)
        if (cell != META_FREE)
            cells[nc++] = cell;
    for (int i = NWORDS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int t = cells[i];
        cells[i] = cells[j];
        cells[j] = t;
    }

    for (int w = 0; w < NWORDS; w++) {
        int cell = cells[w];
        grid_place(&p->blocks[cell], (cell / 3) * 3, (cell % 3) * 3,
                   p->words[w], rand() % PATH_COUNT);
        p->block_of_word[w] = cell;
    }
}
