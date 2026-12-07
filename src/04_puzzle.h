#ifndef PUZZLE_H
#define PUZZLE_H

#include "01_words.h"
#include "03_grid.h"

#define META_FREE 1
#define NWORDS 8

typedef struct {
    Grid blocks[9];
    int words[NWORDS];
    int block_of_word[NWORDS];
    int state[NWORDS];
} Puzzle;

void puzzle_init(Puzzle *p, const char *wordfile);
int puzzle_block_of_meta(int cell);
int puzzle_slot_of_block(const Puzzle *p, int blk);

#endif
