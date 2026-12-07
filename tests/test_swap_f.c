/* Regression test: FLUSSLAUF placed as
     ALS
     UFS
     FLU
   has two solution paths (start F in the middle vs. bottom-left).
   Generated with path 35, the solution via path 37 must still be accepted. */
#include "05_session.h"
#include "02_paths.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GEN_PATH 35
#define ALT_PATH 37

static int find_word(const char *upper)
{
    for (int w = 0; w < words_count(); w++) {
        char buf[WORD_LEN + 1];
        buf[0] = 0;
        for (int k = 0; k < WORD_LEN; k++)
            strcat(buf, words_char(w, k));
        for (char *p = buf; *p; p++)
            if (*p >= 'a' && *p <= 'z')
                *p -= 'a' - 'A';
        if (strcmp(buf, upper) == 0)
            return w;
    }
    return -1;
}

int main(void)
{
    srand(1);
    Session s;
    session_init(&s, "tests/testwords.txt");

    int data = find_word("FLUSSLAUF");
    if (data < 0) {
        printf("FAIL: Flusslauf not in test list\n");
        return 1;
    }

    s.puzzle.words[0] = data;
    s.puzzle.block_of_word[0] = 0;
    s.puzzle.state[0] = 0;
    grid_place(&s.puzzle.blocks[0], 0, 0, data, GEN_PATH);
    Grid *g = &s.puzzle.blocks[0];

    const char *expect[3] = { "ALS", "UFS", "FLU" };
    for (int r = 0; r < 3; r++) {
        char row[4] = { 0, 0, 0, 0 };
        for (int c = 0; c < 3; c++)
            row[c] = grid_char_at(g, r, c)[0];
        if (strcmp(row, expect[r]) != 0) {
            printf("FAIL: layout row %d is %s, expected %s\n", r, row, expect[r]);
            return 1;
        }
    }
    printf("OK: layout is ALS/UFS/FLU (generated with path %d)\n", GEN_PATH);

    s.cursor = (g->baseRow + PATHS[ALT_PATH][0] / 3) * 9 + (g->baseCol + PATHS[ALT_PATH][0] % 3);
    KeyEvent ev = { KEY_DIGIT, 0 };
    session_key(&s, &ev);
    if (s.active != 0) {
        printf("FAIL: start on alternative F not accepted\n");
        return 1;
    }
    for (int k = 1; k < WORD_LEN; k++) {
        int prev = PATHS[ALT_PATH][k - 1], cur = PATHS[ALT_PATH][k];
        KeyEvent mv = { cur / 3 - prev / 3 < 0 ? KEY_UP : cur / 3 - prev / 3 > 0 ? KEY_DOWN
                                                      : cur % 3 - prev % 3 < 0 ? KEY_LEFT : KEY_RIGHT, 0 };
        session_key(&s, &mv);
        if (s.active == -1 && k < WORD_LEN - 1) {
            printf("FAIL: alternative path broke at step %d\n", k);
            return 1;
        }
    }
    if (s.puzzle.state[0] != 2) {
        printf("FAIL: solution via swapped F (path %d) not accepted\n", ALT_PATH);
        return 1;
    }
    printf("OK: FLUSSLAUF solved via path %d although generated with path %d (F start/end swapped)\n",
           ALT_PATH, GEN_PATH);
    return 0;
}
