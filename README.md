# wordsearch-c

A word search solver in C. It reads a puzzle file and prints where each word starts (rows and columns count from 0) and
in which of the eight directions it reads, or that it isn't in the grid.

## Build and run

Needs a C99 compiler and `make`.

```bash
make
./wordsearch              # solves puzzle.txt
./wordsearch my-puzzle.txt
```

```
ALMONDS: row 13, column 3, down-right
APPLES: row 5, column 23, up-right
...
```

## Puzzle files

The grid comes first, one row per line, all rows the same length. Then a blank line, then one word per line. Letters can
be upper or lower case. A grid can have up to 100 rows and 100 columns, and words up to 100 letters. See
[puzzle.txt](puzzle.txt), a 30×30 grid with 31 food words.

`make test` solves the bundled puzzle and the ones in `tests/` and compares the output. The test puzzles cover every
direction, a missing word, Windows line endings and malformed files. CI runs the tests again with AddressSanitizer and
UndefinedBehaviorSanitizer.

## License

[MIT](LICENSE)
