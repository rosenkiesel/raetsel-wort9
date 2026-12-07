#include "03_grid.h"

#include "00_custom_error.h"
#include "02_paths.h"

#include <string.h>

static unsigned int utf8_decode(const unsigned char *p, int *len)
{
    unsigned int cp;
    if (p[0] < 0x80) {
        cp = p[0];
        *len = 1;
    } else if ((p[0] & 0xE0) == 0xC0) {
        cp = p[0] & 0x1F;
        *len = 2;
    } else if ((p[0] & 0xF0) == 0xE0) {
        cp = p[0] & 0x0F;
        *len = 3;
    } else {
        cp = p[0] & 0x07;
        *len = 4;
    }
    for (int i = 1; i < *len; i++)
        cp = (cp << 6) | (p[i] & 0x3F);
    return cp;
}

static int utf8_encode(unsigned int cp, unsigned char *out)
{
    if (cp < 0x80) {
        out[0] = (unsigned char)cp;
        return 1;
    }
    if (cp < 0x800) {
        out[0] = 0xC0 | (cp >> 6);
        out[1] = 0x80 | (cp & 0x3F);
        return 2;
    }
    if (cp < 0x10000) {
        out[0] = 0xE0 | (cp >> 12);
        out[1] = 0x80 | ((cp >> 6) & 0x3F);
        out[2] = 0x80 | (cp & 0x3F);
        return 3;
    }
    out[0] = 0xF0 | (cp >> 18);
    out[1] = 0x80 | ((cp >> 12) & 0x3F);
    out[2] = 0x80 | ((cp >> 6) & 0x3F);
    out[3] = 0x80 | (cp & 0x3F);
    return 4;
}

static unsigned int utf8_to_upper(unsigned int cp)
{
    if (cp >= 'a' && cp <= 'z')
        return cp - 'a' + 'A';
    switch (cp) {
    case 0xE4: return 0xC4;   /* ä -> Ä */
    case 0xF6: return 0xD6;   /* ö -> Ö */
    case 0xFC: return 0xDC;   /* ü -> Ü */
    case 0xDF: return 0x1E9E; /* ß -> ẞ */
    default: return cp;
    }
}

static void utf8_upper_str(const char *in, char out[5])
{
    int len;
    unsigned int cp = utf8_to_upper(utf8_decode((const unsigned char *)in, &len));
    int enc = utf8_encode(cp, (unsigned char *)out);
    out[enc] = 0;
}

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
    return PATHS_INV[path][local];
}

static const char *grid_char_raw(Grid *g, int r, int c)
{
    if (!grid_containts(g, r, c))
        return "";
    int local = (r - g->baseRow) * 3 + (c - g->baseCol);
    int k = path_pos_of_cell(g->chosenPath, local);
    if (k < 0)
        return "";
    return words_char(g->wordIdx, k);
}

bool grid_char_matches(Grid *g, int r, int c, int wordIdx, int n)
{
    const char *at = grid_char_raw(g, r, c);
    if (!at[0])
        return false;
    char a[5], b[5];
    utf8_upper_str(at, a);
    utf8_upper_str(words_char(wordIdx, n), b);
    return strcmp(a, b) == 0;
}

const char *grid_char_at(Grid *g, int r, int c)
{
    static char buf[5];
    const char *at = grid_char_raw(g, r, c);
    if (!at[0])
        return "";
    utf8_upper_str(at, buf);
    return buf;
}
