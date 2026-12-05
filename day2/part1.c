#include <stdio.h>
#include <stdlib.h>

enum colors {
    RED,
    ORANGE,
    YELLOW,
    GREEN,
    BLUE,
    VIOLET,
    ERR
};

int steps_to_from(enum colors start, enum colors end) {
    switch (start) {
        case RED: {
            switch (end) {
                case RED: return 6;
                case ORANGE: return 1;
                case YELLOW: return 2;
                case GREEN: return 3;
                case BLUE: return 4;
                case VIOLET: return 5;
            };
        }
        case ORANGE: {
            switch (end) {
                case RED: return 5;
                case ORANGE: return 6;
                case YELLOW: return 1;
                case GREEN: return 2;
                case BLUE: return 3;
                case VIOLET: return 4;
            };
        }
        case YELLOW: {
            switch (end) {
                case RED: return 4;
                case ORANGE: return 5;
                case YELLOW: return 6;
                case GREEN: return 1;
                case BLUE: return 2;
                case VIOLET: return 3;
            };
        }
        case GREEN: {
            switch (end) {
                case RED: return 3;
                case ORANGE: return 4;
                case YELLOW: return 5;
                case GREEN: return 6;
                case BLUE: return 1;
                case VIOLET: return 2;
            };
        }
        case BLUE: {
            switch (end) {
                case RED: return 2;
                case ORANGE: return 3;
                case YELLOW: return 4;
                case GREEN: return 5;
                case BLUE: return 6;
                case VIOLET: return 1;
            };
        }
        case VIOLET: {
            switch (end) {
                case RED: return 1;
                case ORANGE: return 2;
                case YELLOW: return 3;
                case GREEN: return 4;
                case BLUE: return 5;
                case VIOLET: return 6;
            };
        }
    }
}

enum colors char_to_color(char c) {
    switch (c) {
        case 'r': return RED;
        case 'o': return ORANGE;
        case 'y': return YELLOW;
        case 'g': return GREEN;
        case 'b': return BLUE;
        case 'v': return VIOLET;
        default: return ERR;
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Please provide a file to parse...\nUsage: part1.out <filename>\n");
        return 1;
    }

    char* filename = argv[1];

    FILE* f = fopen(filename, "r");

    enum colors current = RED;
    int steps = 0;

    char c;
    while ((c = fgetc(f)) != EOF) {
        enum colors next_waypoint = char_to_color(c);
        if (next_waypoint != ERR) {
            steps += steps_to_from(current, char_to_color(c));
            current = char_to_color(c);
        }
    }

    fclose(f);

    printf("Steps: %d\n", steps);

    return 0;
}