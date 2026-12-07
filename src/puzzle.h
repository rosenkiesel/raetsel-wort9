#ifndef PUZZLE_H
#define PUZZLE_H

#include "grid.h"
#include "words.h"

#define META_FREE 1
#define NWORDS 8

typedef struct {
    Grid blocks[9];
    char words[NWORDS][WORD_MAX];
    int block_of_word[NWORDS];
    int state[NWORDS];
} Puzzle;

void puzzle_init(Puzzle *p, const char *wordfile);
int puzzle_block_of_meta(int cell);

#endif
