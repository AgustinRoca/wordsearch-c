#!/bin/sh
# Runs ./wordsearch on the puzzles in tests/ and compares the output. Run with `make test`.
set -u
failures=0

# same DESCRIPTION EXPECTED_FILE COMMAND... : the command's output matches the file and nothing is reported on stderr
same() {
    description=$1
    expected=$2
    shift 2
    if "$@" > actual.txt 2> stderr.txt && diff -u "$expected" actual.txt && [ ! -s stderr.txt ]; then
        echo "ok   $description"
    else
        echo "FAIL $description"
        cat stderr.txt
        failures=$((failures + 1))
    fi
}

# fails DESCRIPTION MESSAGE COMMAND... : the command fails and prints MESSAGE on stderr
fails() {
    description=$1
    message=$2
    shift 2
    if "$@" > /dev/null 2> stderr.txt; then
        echo "FAIL $description: it succeeded"
        failures=$((failures + 1))
    elif grep -qF -- "$message" stderr.txt && ! grep -qE 'runtime error|Sanitizer' stderr.txt; then
        echo "ok   $description"
    else
        echo "FAIL $description: expected \"$message\" in"
        cat stderr.txt
        failures=$((failures + 1))
    fi
}

same "the bundled puzzle (puzzle.txt by default)" tests/puzzle.expected ./wordsearch
same "every direction, lower case, a missing word" tests/small.expected ./wordsearch tests/small.txt
sed 's/$/\r/' tests/small.txt > crlf.txt
same "Windows line endings" tests/small.expected ./wordsearch crlf.txt
fails "rows of different lengths" "uneven.txt:3: this row has 3 letters, the first one has 4" ./wordsearch tests/uneven.txt
fails "a grid row with a digit" "digit.txt:2: a grid row must have only letters" ./wordsearch tests/digit.txt
fails "a missing file" "no-such-file.txt" ./wordsearch no-such-file.txt
printf '\n\n' > empty.txt
fails "a file without a grid" "there is no grid" ./wordsearch empty.txt
fails "two arguments" "Usage" ./wordsearch a b

rm -f actual.txt stderr.txt crlf.txt empty.txt
echo "$failures failure(s)"
[ "$failures" -eq 0 ]
