CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -O2

GEN = tools/gen_paths
PATHS_H = src/paths.h

all: $(PATHS_H)

$(PATHS_H): $(GEN)
	mkdir -p src
	./$(GEN) $(PATHS_H)

$(GEN): tools/gen_paths.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(GEN)

.PHONY: all clean
