#include "03_grid.h"

#include "00_custom_error.h"
#include "02_paths.h"

#include <string.h>

void grid_clear(Grid *g)
{
    g->chosenPath = -1;
    g->wordIdx = -1;
    g->baseRow = -1;
    g->baseCol = -1;
}

void grid_place(Grid *g, int baseRow, int baseCol, int wordIdx, int path)
{
    g->baseRow = baseRow;
    g->baseCol = baseCol;
    g->wordIdx = wordIdx;
    g->chosenPath = path;
}

bool grid_containts(Grid *g, int row, int col)
{
    return row >= g->baseRow && row < g->baseRow + 3 &&
           col >= g->baseCol && col < g->baseCol + 3;
}

bool grid_cells_adjacent(Grid *g, int r1, int c1, int r2, int c2)
{
    if (!grid_containts(g, r1, c1) || !grid_containts(g, r2, c2))
        return false;
    int dr = r1 - r2;
    int dc = c1 - c2;
    if (dr < 0)
        dr = -dr;
    if (dc < 0)
        dc = -dc;
    return dr + dc == 1;
}

static int path_pos_of_cell(int path, int local)
{
    for (int k = 0; k < WORD_LEN; k++)
        if (PATHS[path][k] == local)
            return k;
    return -1;
}

bool grid_char_matches(Grid *g, int r, int c, int wordIdx, int n)
{
    const char *at = grid_char_at(g, r, c);
    if (!at[0])
        return false;
    return strcmp(at, words_char(wordIdx, n)) == 0;
}

const char *grid_char_at(Grid *g, int r, int c)
{
    if (!grid_containts(g, r, c))
        return "";
    int local = (r - g->baseRow) * 3 + (c - g->baseCol);
    int k = path_pos_of_cell(g->chosenPath, local);
    if (k < 0)
        return "";
    return words_char(g->wordIdx, k);
}
