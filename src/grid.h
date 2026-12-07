#ifndef GRID_H
#define GRID_H

#include "words.h"

typedef struct {
    char letters[WORD_LEN][WORD_CELL];
    int word;
} Grid;

void grid_clear(Grid *g);
void grid_place(Grid *g, int word_slot, int data_idx, const unsigned char *path);
int cells_adjacent(int a, int b);

#endif
