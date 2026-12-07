#include "words.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int words_utf8_len(const char *s)
{
    int n = 0;
    for (const unsigned char *p = (const unsigned char *)s; *p; p++)
        if ((*p & 0xC0) != 0x80)
            n++;
    return n;
}

int words_utf8_char_len(const unsigned char *p)
{
    int len = 1;
    while (len < 4 && p[len] && (p[len] & 0xC0) == 0x80)
        len++;
    return len;
}

void words_utf8_char_at(const char *s, int k, char out[5])
{
    const unsigned char *p = (const unsigned char *)s;
    for (int i = 0; i < k; i++)
        p += words_utf8_char_len(p);
    int len = words_utf8_char_len(p);
    memcpy(out, p, len);
    out[len] = 0;
}

int words_load(const char *path, char out[][WORD_MAX], int max)
{
    FILE *f = fopen(path, "r");
    if (!f)
        return -1;
    char line[128];
    int n = 0;
    while (n < max && fgets(line, sizeof line, f)) {
        line[strcspn(line, "\r\n")] = 0;
        if (words_utf8_len(line) == WORD_LEN) {
            strcpy(out[n], line);
            n++;
        }
    }
    fclose(f);
    return n;
}

void words_pick(char pool[][WORD_MAX], int n, char out[][WORD_MAX], int k)
{
    static int idx[1024];
    for (int i = 0; i < n; i++)
        idx[i] = i;
    for (int i = 0; i < k && i < n; i++) {
        int j = i + rand() % (n - i);
        int t = idx[i];
        idx[i] = idx[j];
        idx[j] = t;
        strcpy(out[i], pool[idx[i]]);
    }
}
