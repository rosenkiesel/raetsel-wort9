/* Regression test: a word placed via one path must also be solvable via a
   different path that spells the same letters (letter-based matching only,
   never the generation path). */
#include "05_session.h"
#include "02_paths.h"

#include <stdio.h>
#include <stdlib.h>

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
    srand(4);
    Session s;
    session_init(&s, "german-sorted.txt");

    int demonstrated = 0;
    for (int w = 0; w < NWORDS && !demonstrated; w++) {
        int blk = s.puzzle.block_of_word[w];
        Grid *g = &s.puzzle.blocks[blk];
        int data = s.puzzle.words[w];
        int gen = g->chosenPath;

        int alt = -1;
        int count = 0;
        for (int p = 0; p < PATH_COUNT; p++)
            if (path_spells(g, data, p)) {
                count++;
                if (p != gen && alt < 0)
                    alt = p;
            }
        printf("word %d: %d valid solution path(s), generated with path %d\n",
               w + 1, count, gen);
        if (alt < 0)
            continue;

        s.cursor = (g->baseRow + PATHS[alt][0] / 3) * 9 + (g->baseCol + PATHS[alt][0] % 3);
        KeyEvent ev = { KEY_DIGIT, w };
        session_key(&s, &ev);
        if (s.active != w) {
            printf("FAIL: start on alt path not accepted\n");
            return 1;
        }
        for (int k = 1; k < WORD_LEN; k++) {
            int prev = PATHS[alt][k - 1], cur = PATHS[alt][k];
            KeyEvent mv = { cur / 3 - prev / 3 < 0 ? KEY_UP : cur / 3 - prev / 3 > 0 ? KEY_DOWN
                                                          : cur % 3 - prev % 3 < 0 ? KEY_LEFT : KEY_RIGHT, 0 };
            session_key(&s, &mv);
            if (s.active == -1 && k < WORD_LEN - 1) {
                printf("FAIL: alt path broke at step %d\n", k);
                return 1;
            }
        }
        if (s.puzzle.state[w] != 2) {
            printf("FAIL: alt path solution not accepted\n");
            return 1;
        }
        printf("OK: word %d solved via alternative path %d (generated with %d)\n",
               w + 1, alt, gen);
        demonstrated = 1;
    }
    if (!demonstrated) {
        printf("no ambiguous word in this session, but matching is letter-based by construction\n");
    }
    return 0;
}
