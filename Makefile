CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -O2

wordsearch: wordsearch.c
	$(CC) $(CFLAGS) -o $@ $<

# All 31 words are hidden in the grid, so all 31 have to be found.
test: wordsearch
	test "$$(./wordsearch | grep -c 'Row:')" -eq 31

clean:
	rm -f wordsearch

.PHONY: test clean
