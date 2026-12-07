/* Regression test: with GEHEIMNIS and HEIMSIEGE in one puzzle, the player can
   partially trace "HEIM" inside the GEHEIMNIS block (wrong word), but the trace
   must fail before completing, because the block cannot spell HEIMSIEGE. */
#include "05_session.h"
#include "02_paths.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int find_word(const char *upper)
{
    for (int w = 0; w < words_count(); w++) {
        char buf[WORD_LEN + 1];
        buf[0] = 0;
        for (int k = 0; k < WORD_LEN; k++) {
            strcat(buf, words_char(w, k));
        }
        for (char *p = buf; *p; p++)
            if (*p >= 'a' && *p <= 'z')
                *p -= 'a' - 'A';
        if (strcmp(buf, upper) == 0)
            return w;
    }
    return -1;
}

static int path_spells(Grid *g, int data, int p)
{
    for (int k = 0; k < WORD_LEN; k++) {
        int cell = PATHS[p][k];
        if (!grid_char_matches(g, g->baseRow + cell / 3, g->baseCol + cell % 3, data, k))
            return 0;
    }
    return 1;
}

int main(void)
{
    srand(1);
    Session s;
    session_init(&s, "tests/testwords.txt");

    int g = find_word("GEHEIMNIS");
    int h = find_word("HEIMSIEGE");
    if (g < 0 || h < 0) {
        printf("FAIL: test words not found\n");
        return 1;
    }

    const int gen = 0; /* generation path of the GEHEIMNIS block */
    s.puzzle.words[0] = g;
    s.puzzle.words[1] = h;
    s.puzzle.block_of_word[0] = 0;
    s.puzzle.block_of_word[1] = 2;
    grid_place(&s.puzzle.blocks[0], 0, 0, g, gen);
    grid_place(&s.puzzle.blocks[2], 0, 6, h, 1);
    s.puzzle.state[0] = 0;
    s.puzzle.state[1] = 0;

    Grid *blk0 = &s.puzzle.blocks[0];

    /* GEHEIMNIS occupies PATHS[gen][0..8]; H,E,I,M are at positions 2..5 */
    int start = PATHS[gen][2];
    s.cursor = (blk0->baseRow + start / 3) * 9 + (blk0->baseCol + start % 3);
    KeyEvent ev = { KEY_DIGIT, 1 }; /* try to solve HEIMSIEGE */
    session_key(&s, &ev);
    if (s.active != 1 || s.trace_len != 1) {
        printf("FAIL: start on H of wrong word not accepted\n");
        return 1;
    }

    for (int k = 3; k <= 5; k++) { /* E, I, M */
        int prev = PATHS[gen][k - 1], cur = PATHS[gen][k];
        KeyEvent mv = { cur / 3 - prev / 3 < 0 ? KEY_UP : cur / 3 - prev / 3 > 0 ? KEY_DOWN
                                                      : cur % 3 - prev % 3 < 0 ? KEY_LEFT : KEY_RIGHT, 0 };
        session_key(&s, &mv);
        if (s.active != 1 || s.trace_len != k - 1) {
            printf("FAIL: partial HEIM trace broke at letter %d\n", k - 1);
            return 1;
        }
    }
    printf("OK: partial trace HEIM (4 letters) accepted inside wrong word\n");

    for (int p = 0; p < PATH_COUNT; p++)
        if (path_spells(blk0, h, p)) {
            printf("FAIL: GEHEIMNIS block can fully spell HEIMSIEGE (path %d)\n", p);
            return 1;
        }

    int guard = 0;
    while (s.active != -1 && guard++ < 20) {
        KeyEvent mv = { KEY_RIGHT, 0 };
        session_key(&s, &mv);
        if (s.active != -1) {
            mv = (KeyEvent){ KEY_DOWN, 0 };
            session_key(&s, &mv);
        }
    }
    if (s.active != -1) {
        printf("FAIL: trace never failed\n");
        return 1;
    }
    if (s.puzzle.state[1] != 0) {
        printf("FAIL: failed trace left word active\n");
        return 1;
    }
    printf("OK: trace failed as expected and reset to navigation\n");
    return 0;
}
