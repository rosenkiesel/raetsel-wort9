CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -O2

GEN = tools/gen_paths
PATHS_H = src/paths.h
BIN = wort9
SRC = src/main.c src/words.c src/grid.c src/puzzle.c src/session.c src/input.c src/render.c
HDR = $(wildcard src/*.h)

all: $(BIN) $(PATHS_H)

$(BIN): $(SRC) $(HDR) $(PATHS_H)
	$(CC) $(CFLAGS) -Isrc -o $@ $(SRC)

$(PATHS_H): $(GEN)
	mkdir -p src
	./$(GEN) $(PATHS_H)

$(GEN): tools/gen_paths.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(GEN) $(BIN)

.PHONY: all clean
