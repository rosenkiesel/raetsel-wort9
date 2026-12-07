#ifndef GRID_H
#define GRID_H

typedef struct {
    char letters[9][5]; /* UTF-8 character per cell (max 4 bytes + NUL), empty = "" */
    int word;
} Grid;

void grid_clear(Grid *g);
void grid_place(Grid *g, const char *word, const unsigned char *path, int word_idx);
int cells_adjacent(int a, int b);

#endif
