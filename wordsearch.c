#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ROWS 100
#define MAX_COLUMNS 100
#define MAX_WORDS 500
#define MAX_WORD_LENGTH 100
#define MAX_LINE 1024
#define DEFAULT_PUZZLE "puzzle.txt"

typedef enum {RIGHT, LEFT, UP, DOWN, UP_RIGHT, UP_LEFT, DOWN_RIGHT, DOWN_LEFT} orientation;

typedef struct {
    char grid[MAX_ROWS][MAX_COLUMNS + 1];
    int rows;
    int columns;
    char words[MAX_WORDS][MAX_WORD_LENGTH + 1];
    int wordCount;
} wordPuzzle;

typedef struct{
    int found;
    int row;
    int column;
    orientation orientation;
} wordPosition;

int readPuzzle(FILE * file, const char * fileName, wordPuzzle * puzzle);
int readLetters(const char * line, char * destination, int maxLength);
const char * orientationString(orientation orientation);
wordPosition findWord(const wordPuzzle * puzzle, const char * word);
int checkOrientation(const wordPuzzle * puzzle, const char * word, int wordLength, int startRow, int startColumn,
                     orientation orientation);
int getRowIncrement(orientation orientation);
int getColumnIncrement(orientation orientation);

/*
 * Usage: wordsearch [puzzle file], puzzle.txt by default. The file has the grid, one row per line, then a blank line,
 * then one word per line. Letters may be upper or lower case. Prints where each word starts (rows and columns count
 * from 0) and in which direction it reads.
 */
int main(int argc, char * argv[]){
    if (argc > 2) {
        fprintf(stderr, "Usage: %s [puzzle file]\n", argv[0]);
        return EXIT_FAILURE;
    }
    const char * fileName = argc == 2 ? argv[1] : DEFAULT_PUZZLE;
    FILE * file = fopen(fileName, "r");
    if (file == NULL) {
        perror(fileName);
        return EXIT_FAILURE;
    }
    static wordPuzzle puzzle;
    int ok = readPuzzle(file, fileName, &puzzle);
    fclose(file);
    if (!ok) {
        return EXIT_FAILURE;
    }

    for(int i = 0; i < puzzle.wordCount; i++){
        wordPosition position = findWord(&puzzle, puzzle.words[i]);
        if (position.found) {
            printf("%s: row %d, column %d, %s\n", puzzle.words[i], position.row, position.column,
                   orientationString(position.orientation));
        } else {
            printf("%s: not found\n", puzzle.words[i]);
        }
    }
    return 0;
}

/* Reads the grid and the words, upper-casing them. Prints what's wrong and returns 0 if the file isn't a puzzle. */
int readPuzzle(FILE * file, const char * fileName, wordPuzzle * puzzle){
    char line[MAX_LINE];
    int lineNumber = 0;
    int readingWords = 0;
    puzzle->rows = 0;
    puzzle->columns = 0;
    puzzle->wordCount = 0;
    while (fgets(line, MAX_LINE, file) != NULL) {
        lineNumber++;
        int length = strlen(line);
        if (length > 0 && line[length - 1] == '\n') {
            line[--length] = 0;
        } else if (!feof(file)) {
            fprintf(stderr, "%s:%d: the line is too long\n", fileName, lineNumber);
            return 0;
        }
        if (length > 0 && line[length - 1] == '\r') {
            line[--length] = 0;
        }

        if (length == 0) {
            // blank lines before the grid are skipped; the first one after it starts the words
            if (puzzle->rows > 0) {
                readingWords = 1;
            }
            continue;
        }
        if (!readingWords) {
            if (puzzle->rows == MAX_ROWS) {
                fprintf(stderr, "%s:%d: the grid has more than %d rows\n", fileName, lineNumber, MAX_ROWS);
                return 0;
            }
            int columns = readLetters(line, puzzle->grid[puzzle->rows], MAX_COLUMNS);
            if (columns < 0) {
                fprintf(stderr, "%s:%d: a grid row must have only letters, at most %d\n", fileName, lineNumber,
                        MAX_COLUMNS);
                return 0;
            }
            if (puzzle->rows > 0 && columns != puzzle->columns) {
                fprintf(stderr, "%s:%d: this row has %d letters, the first one has %d\n", fileName, lineNumber,
                        columns, puzzle->columns);
                return 0;
            }
            puzzle->columns = columns;
            puzzle->rows++;
        } else {
            if (puzzle->wordCount == MAX_WORDS) {
                fprintf(stderr, "%s:%d: there are more than %d words\n", fileName, lineNumber, MAX_WORDS);
                return 0;
            }
            if (readLetters(line, puzzle->words[puzzle->wordCount], MAX_WORD_LENGTH) < 0) {
                fprintf(stderr, "%s:%d: a word must have only letters, at most %d\n", fileName, lineNumber,
                        MAX_WORD_LENGTH);
                return 0;
            }
            puzzle->wordCount++;
        }
    }
    if (puzzle->rows == 0) {
        fprintf(stderr, "%s: there is no grid\n", fileName);
        return 0;
    }
    return 1;
}

/* Copies the line upper-cased and returns its length, or -1 if it has something other than letters or is too long. */
int readLetters(const char * line, char * destination, int maxLength){
    int length = strlen(line);
    if (length > maxLength) {
        return -1;
    }
    for (int i = 0; i < length; i++) {
        if (!isalpha((unsigned char) line[i])) {
            return -1;
        }
        destination[i] = toupper((unsigned char) line[i]);
    }
    destination[length] = 0;
    return length;
}

const char * orientationString(orientation orientation){
    switch(orientation){
        case RIGHT: return "right";
        case LEFT: return "left";
        case UP: return "up";
        case DOWN: return "down";
        case UP_RIGHT: return "up-right";
        case UP_LEFT: return "up-left";
        case DOWN_RIGHT: return "down-right";
        case DOWN_LEFT: return "down-left";
    }
    return "?";
}

/* The first place the word starts, going through the rows, then the columns, then the directions in enum order. */
wordPosition findWord(const wordPuzzle * puzzle, const char * word){
    wordPosition position = {0, 0, 0, RIGHT};
    int wordLength = strlen(word);
    for(int row = 0; row < puzzle->rows; row++){
        for(int column = 0; column < puzzle->columns; column++){
            if(puzzle->grid[row][column] != word[0]){
                continue;
            }
            for(int direction = RIGHT; direction <= DOWN_LEFT; direction++){
                if(checkOrientation(puzzle, word, wordLength, row, column, (orientation) direction)){
                    position.found = 1;
                    position.row = row;
                    position.column = column;
                    position.orientation = (orientation) direction;
                    return position;
                }
            }
        }
    }
    return position;
}

int checkOrientation(const wordPuzzle * puzzle, const char * word, int wordLength, int startRow, int startColumn,
                     orientation orientation){
    int rowIncrement = getRowIncrement(orientation);
    int columnIncrement = getColumnIncrement(orientation);

    for(int wordIndex = 0; wordIndex < wordLength; wordIndex++){
        int row = startRow + wordIndex * rowIncrement;
        int column = startColumn + wordIndex * columnIncrement;
        if(row < 0 || row >= puzzle->rows || column < 0 || column >= puzzle->columns
            || word[wordIndex] != puzzle->grid[row][column]){
            return 0;
        }
    }
    return 1;
}

int getRowIncrement(orientation orientation){
    switch(orientation){
        case UP:
        case UP_RIGHT:
        case UP_LEFT:
            return -1;
        case DOWN:
        case DOWN_RIGHT:
        case DOWN_LEFT:
            return 1;
        default:
            return 0;
    }
}

int getColumnIncrement(orientation orientation){
    switch(orientation){
        case RIGHT:
        case UP_RIGHT:
        case DOWN_RIGHT:
            return 1;
        case LEFT:
        case UP_LEFT:
        case DOWN_LEFT:
            return -1;
        default:
            return 0;
    }
}
