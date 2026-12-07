#include "puzzle.h"

#include "paths.h"

#include <stdio.h>
#include <stdlib.h>

int puzzle_block_of_meta(int cell)
{
    int mr = cell / 9;
    int mc = cell % 9;
    return (mr / 3) * 3 + (mc / 3);
}

void puzzle_init(Puzzle *p, const char *wordfile)
{
    int n = words_load(wordfile);
    if (n < NWORDS) {
        fprintf(stderr, "not enough 9-letter words in %s (need %d, got %d)\n",
                wordfile, NWORDS, n);
        exit(1);
    }
    words_pick(p->words, NWORDS);

    for (int i = 0; i < 9; i++)
        grid_clear(&p->blocks[i]);
    for (int w = 0; w < NWORDS; w++)
        p->state[w] = 0;

    int w = 0;
    for (int cell = 0; cell < 9; cell++) {
        if (cell == META_FREE)
            continue;
        grid_place(&p->blocks[cell], w, p->words[w], PATHS[rand() % PATH_COUNT]);
        p->block_of_word[w] = cell;
        w++;
    }
}
