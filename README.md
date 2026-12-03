# wordsearch-c

A word search solver in C. It looks for 31 food words in a hard-coded 30×30 letter grid, in all eight directions, and
prints the row, column and direction where each one starts (rows and columns count from 0).

## Build and run

Needs a C99 compiler and `make`.

```bash
make
./wordsearch
```

`make test` checks that every word is found.

## License

[MIT](LICENSE)
