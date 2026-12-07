#ifndef WORDS_H
#define WORDS_H

#include <stdbool.h>

#define WORD_LEN 9

/* loads wordlist from file UTF-8 file */
int words_load(const char *path);

/* give number of available words (might be less than in HUGE file) */
int words_count(void);

/* choose k words in a randomized fashion */
void words_pick(int out[], int k);

/* compare characters from two words */
bool words_char_same(int w1, int k1, int w2, int k2);

/* k-th UTF-8 character of word w as string (internal storage, do not modify) */
const char *words_char(int w, int k);

/* lexicographic (codepoint-wise) comparison of two words */
int words_cmp(int w1, int w2);

#endif
