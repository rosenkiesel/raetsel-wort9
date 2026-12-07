#ifndef WORDS_H
#define WORDS_H

#define WORD_LEN 9
#define WORD_MAX 19 /* 9 UTF-8 letters (max 2 bytes each) + NUL */

int words_utf8_len(const char *s);
int words_load(const char *path, char out[][WORD_MAX], int max);
void words_pick(char pool[][WORD_MAX], int n, char out[][WORD_MAX], int k);

#endif
