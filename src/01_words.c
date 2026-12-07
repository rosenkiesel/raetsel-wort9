#include "01_words.h"

#include "00_custom_error.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WORD_CELL 5
#define WORDS_CAP 1024

static char words_data[WORDS_CAP][WORD_LEN][WORD_CELL];
static int words_n;

static int utf8_char_len(const unsigned char *p)
{
    MY_ASSERT(p[0] != 0 && (p[0] & 0xC0) != 0x80, "invalid UTF-8: stray continuation byte");
    MY_ASSERT(p[0] <= 0xF4, "invalid UTF-8: lead byte out of range");
    int len = 1;
    while (len < 4 && p[len] && (p[len] & 0xC0) == 0x80)
        len++;
    return len;
}

static int utf8_len(const char *s)
{
    int n = 0;
    for (const unsigned char *p = (const unsigned char *)s; *p; p += utf8_char_len(p))
        n++;
    return n;
}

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

int words_load(const char *path)
{
    FILE *f = fopen(path, "r");
    MY_ASSERT(f != NULL, "cannot open word list file");
    char line[128];
    words_n = 0;
    while (words_n < WORDS_CAP && fgets(line, sizeof line, f)) {
        line[strcspn(line, "\r\n")] = 0;
        if (line[0] == 0)
            continue;
        MY_ASSERT(utf8_len(line) == WORD_LEN, "word is not exactly 9 letters");
        const unsigned char *p = (const unsigned char *)line;
        for (int k = 0; k < WORD_LEN; k++) {
            int len = utf8_char_len(p);
            unsigned int cp = utf8_to_upper(utf8_decode(p, &len));
            int enc = utf8_encode(cp, (unsigned char *)words_data[words_n][k]);
            words_data[words_n][k][enc] = 0;
            p += len;
        }
        words_n++;
    }
    fclose(f);
    return words_n;
}

int words_count(void)
{
    return words_n;
}

const char *words_char(int w, int k)
{
    MY_ASSERT(w >= 0 && w < words_n, "word index out of range");
    MY_ASSERT(k >= 0 && k < WORD_LEN, "char index out of range");
    return words_data[w][k];
}

bool words_char_same(int w1, int k1, int w2, int k2)
{
    return strcmp(words_char(w1, k1), words_char(w2, k2)) == 0;
}

int words_cmp(int w1, int w2)
{
    for (int k = 0; k < WORD_LEN; k++) {
        int c = strcmp(words_char(w1, k), words_char(w2, k));
        if (c != 0)
            return c;
    }
    return 0;
}

void words_pick(int out[], int k)
{
    static int idx[WORDS_CAP];
    for (int i = 0; i < words_n; i++)
        idx[i] = i;
    for (int i = 0; i < k && i < words_n; i++) {
        int j = i + rand() % (words_n - i);
        int t = idx[i];
        idx[i] = idx[j];
        idx[j] = t;
        out[i] = idx[i];
    }
}
