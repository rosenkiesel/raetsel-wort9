#include "grid.h"

#include <string.h>

void grid_clear(Grid *g)
{
    memset(g->letters, 0, sizeof g->letters);
    g->word = -1;
}

void grid_place(Grid *g, const char *word, const unsigned char *path, int word_idx)
{
    grid_clear(g);
    for (int k = 0; k < 9; k++)
        g->letters[path[k]] = word[k];
    g->word = word_idx;
}

int cells_adjacent(int a, int b)
{
    int ar = a / 3, ac = a % 3;
    int br = b / 3, bc = b % 3;
    int dr = ar - br;
    int dc = ac - bc;
    if (dr < 0)
        dr = -dr;
    if (dc < 0)
        dc = -dc;
    return dr + dc == 1;
}
