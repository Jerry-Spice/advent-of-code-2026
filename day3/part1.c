#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Please provide an input file\n");
        return 1;
    }


    // READ FILE AND FILL OUT NOTABLE FEATURES
    char* filename = argv[1];
    FILE* f = fopen(filename, "r");

    int length = 0;
    int cols = 0;
    int rows = 0;
    char c = 0;

    while ((c = fgetc(f)) != EOF) {
        if (c == '\n') {
            rows++;
        }
        if (rows == 0) {
            cols++;
        }
        length++;
    }

    rewind(f);

    char* buffer = (char*)malloc(sizeof(char) * length);
    int index = 0;
    while ((c = fgetc(f)) != EOF) {
        if (c != '\n') {
            buffer[index] = c;
            index++;
        }
    }

    fclose(f);

    // FIGURE OUT HOW MANY SQUARES THERE ARE

    // Notice that we can just read left to right and when we hit a # we can then just try to make a square with all subsequent # in the same line.
    // This creates a loop invariant where we only need to check row by row since after a row has been cleared we know it won't create any more squares since otherwise it would be included already
    // This also avoids overcounting
    int squares = 0;
    int offset = 0;
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            offset = col + row * cols;
            if (buffer[offset] == '#') {
                // Now we need to check for subsequent squares
                for (int col_2 = col + 1; col_2 < cols; col_2++) {
                    if (buffer[offset + col_2 - col] == '#') { // Found top right corner
                        // Check for bottom left and bottom right corner
                        int width = col_2 - col;
                        int offset_2 = col + (row + width) * cols;
                        if (buffer[offset_2] == '#' && buffer[offset_2 + width] == '#') {
                            squares++;
                        }
                    }
                }
            }
        }
    }

    printf("Squares: %d\n", squares);

    return 0;

}