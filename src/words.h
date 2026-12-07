#ifndef WORDS_H
#define WORDS_H

#define WORD_LEN 9
#define WORD_CELL 5
#define WORDS_CAP 1024

int words_load(const char *path);
int words_count(void);
const char *words_char(int w, int k);
void words_pick(int out[], int k);

#endif
