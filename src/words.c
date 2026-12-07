#include "words.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char words_data[WORDS_CAP][WORD_LEN][WORD_CELL];
static int words_n;

static int utf8_char_len(const unsigned char *p)
{
    int len = 1;
    while (len < 4 && p[len] && (p[len] & 0xC0) == 0x80)
        len++;
    return len;
}

static int utf8_len(const char *s)
{
    int n = 0;
    for (const unsigned char *p = (const unsigned char *)s; *p; p++)
        if ((*p & 0xC0) != 0x80)
            n++;
    return n;
}

int words_load(const char *path)
{
    FILE *f = fopen(path, "r");
    if (!f)
        return -1;
    char line[128];
    words_n = 0;
    while (words_n < WORDS_CAP && fgets(line, sizeof line, f)) {
        line[strcspn(line, "\r\n")] = 0;
        if (utf8_len(line) != WORD_LEN)
            continue;
        const unsigned char *p = (const unsigned char *)line;
        for (int k = 0; k < WORD_LEN; k++) {
            int len = utf8_char_len(p);
            memcpy(words_data[words_n][k], p, len);
            words_data[words_n][k][len] = 0;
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
    return words_data[w][k];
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
