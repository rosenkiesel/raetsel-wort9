CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -O2

GEN = tools/gen_paths
PATHS_H = src/02_paths.h
BIN = wort9
SRC = src/08_main.c src/01_words.c src/03_grid.c src/04_puzzle.c src/05_session.c src/06_input.c src/07_render.c
HDR = $(wildcard src/*.h)

all: $(BIN) $(PATHS_H)

$(BIN): $(SRC) $(HDR) $(PATHS_H)
	$(CC) $(CFLAGS) -Isrc -o $@ $(SRC)

$(PATHS_H): $(GEN)
	mkdir -p src
	./$(GEN) $(PATHS_H)

$(GEN): tools/gen_paths.c
	$(CC) $(CFLAGS) -o $@ $<

TESTSRC = src/01_words.c src/03_grid.c src/04_puzzle.c src/05_session.c

webdata: $(PATHS_H)
	mkdir -p web
	python3 tools/gen_webdata.py

test: $(BIN) $(PATHS_H)
	$(CC) $(CFLAGS) -Isrc -o /tmp/test_alt_path tests/test_alt_path.c $(TESTSRC)
	$(CC) $(CFLAGS) -Isrc -o /tmp/test_shared_prefix tests/test_shared_prefix.c $(TESTSRC)
	$(CC) $(CFLAGS) -Isrc -o /tmp/test_swap_f tests/test_swap_f.c $(TESTSRC)
	/tmp/test_alt_path
	/tmp/test_shared_prefix
	/tmp/test_swap_f

clean:
	rm -f $(GEN) $(BIN)

.PHONY: all clean test webdata
