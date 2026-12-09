CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -O2

wordsearch: wordsearch.c
	$(CC) $(CFLAGS) -o $@ $<

# Solves the puzzles in tests/ and compares the output (see tests.sh).
test: wordsearch
	sh tests.sh

clean:
	rm -f wordsearch

.PHONY: test clean
