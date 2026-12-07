#include "grid.h"

#include "words.h"

#include <string.h>

void grid_clear(Grid *g)
{
    memset(g->letters, 0, sizeof g->letters);
    g->word = -1;
}

void grid_place(Grid *g, const char *word, const unsigned char *path, int word_idx)
{
    grid_clear(g);
    const unsigned char *p = (const unsigned char *)word;
    for (int k = 0; k < 9; k++) {
        int len = words_utf8_char_len(p);
        memcpy(g->letters[path[k]], p, len);
        g->letters[path[k]][len] = 0;
        p += len;
    }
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
