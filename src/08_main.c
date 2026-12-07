#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "06_input.h"
#include "07_render.h"
#include "05_session.h"

int main(int argc, char **argv)
{
    const char *wordfile = argc > 1 ? argv[1] : "german-sorted.txt";
    srand((unsigned)time(NULL));

    Session s;
    session_init(&s, wordfile);

    input_init();
    printf("\033[?1049h");
    while (!s.done) {
        render(&s);
        KeyEvent ev = input_read();
        session_key(&s, &ev);
    }
    render(&s);
    input_read();
    printf("\033[?1049l\n");
    input_restore();
    return 0;
}
