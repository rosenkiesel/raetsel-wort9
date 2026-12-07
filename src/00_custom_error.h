#ifndef CUSTOM_ERROR_H
#define CUSTOM_ERROR_H

#include <stdio.h>
#include <stdlib.h>

#define MY_ASSERT(cnd, msg)                                          \
    do {                                                             \
        if (!(cnd)) {                                                \
            fprintf(stderr, "%s:%d: MY_ASSERT failed: %s | %s\n",   \
                    __FILE__, __LINE__, (msg), #cnd);                \
            exit(EXIT_FAILURE);                                      \
        }                                                            \
    } while (0)

#endif
