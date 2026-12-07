#include "03_grid.h"

#include "01_words.h"

#include <string.h>

void grid_clear(Grid *g)
{
    memset(g->letters, 0, sizeof g->letters);
    g->word = -1;
}

void grid_place(Grid *g, int word_slot, int data_idx, const unsigned char *path)
{
    grid_clear(g);
    for (int k = 0; k < WORD_LEN; k++)
        strcpy(g->letters[path[k]], words_char(data_idx, k));
    g->word = word_slot;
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
