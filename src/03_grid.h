#ifndef GRID_H
#define GRID_H

#include "01_words.h"

/* this is an implementation detail,
   no other code should rely on it.
   might change without notice */
typedef struct {
    int chosenPath;
    int wordIdx;
    int baseRow; // this grid is on rows baseRow + 0..2
    int baseCol; // this grid is on cols baseCol + 0..2
} Grid;


/* clear a grid */
void grid_clear(Grid *g);

/* place a grid in a particular place with a certain word in a certain path */
void grid_place(Grid *g, int baseRow, int baseCol, int wordIdx, int path);

/* check whether the grid covers a certain place */
bool grid_containts(Grid *g, int row, int col);

/* check if two places are both in the grid and are adjacent */
bool grid_cells_adjacent(Grid *g, int r1, int c1, int r2, int c2);

/* check if a certain place matches the n'th char of a particular word */
/* this compares just the char in that place, so it might be from the
   'wrong' word, or from the 'wrong' position and still be a match */
bool grid_char_matches(Grid *g, int r, int c, int wordIdx, int n);

/* UTF-8 character at a place covered by the grid ("" if not covered) */
const char *grid_char_at(Grid *g, int r, int c);

#endif
