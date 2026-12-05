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
        printf("Please provide a file to parse...\nUsage: part2.out <filename>\n");
        return 1;
    }

    char * filename = argv[1];

    FILE* f = fopen(filename, "r");

    // I'm going to define this list s.t.
    // [0] = RED
    // [1] = ORANGE
    // [2] = YELLOW
    // [3] = GREEN
    // [4] = BLUE
    // [5] = VIOLET
    char color_chars[6] = {'r','o','y','g','b','v'};
    int color_counts[6] = {0, 0, 0, 0, 0};

    char c;
    while ((c = fgetc(f)) != EOF) {
        enum colors next_waypoint = char_to_color(c);
        if (next_waypoint != ERR) {
            switch (next_waypoint) {
                case RED: color_counts[0]++;break;
                case ORANGE: color_counts[1]++;break;
                case YELLOW: color_counts[2]++;break;
                case GREEN: color_counts[3]++;break;
                case BLUE: color_counts[4]++;break;
                case VIOLET: color_counts[5]++;break;
            }
        }
    }

    // This problem has a greedy solution, always print the current color you're at and otherwise print the next color in the sequnce going in reverse
    // But since we always start at red we should always exaughst all the red printings first then move on to violet...

    for (int j = 0; j < color_counts[0]; j++) {
        printf("%c", color_chars[0]);
    }

    for (int i = 5; i > 0; i--) {
        for (int j = 0; j < color_counts[i]; j++) {
            printf("%c", color_chars[i]);
        }
    }

    printf("\n");

    fclose(f);

    return 0;
}