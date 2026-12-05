#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Please provide a file to parse...\nUsage: ./day1 <filename>\n");
        return 1;
    }

    char* filename = argv[1];
    FILE* f = fopen(filename, "r");

    // Read the integers in from the file
    int lines = 0;
    char c;
    while ((c = fgetc(f)) != EOF) {
        if (c == '\n') {
            lines++;
        }
    }

    rewind(f);

    int* raw_numbers = (int*)malloc(sizeof(int) * lines);
    int _temp = 0;
    char buffer[4];
    buffer[3] = '\0';
    int i = 0;
    int max_value = 0;
    while ((c = fgetc(f)) != EOF) {
        if (c == '\n') {
            i = 0;
            raw_numbers[_temp] = atoi(buffer);
            if (max_value < raw_numbers[_temp]) {
                max_value = raw_numbers[_temp];
            }
            _temp++;
        } else {
            buffer[i] = c;
            i++;
        }
    }

    // Create a "hash map" where each of the numbers is the key and the value is the number of appearances
    int* hash_map = (int*)malloc(sizeof(int) * (max_value + 1));
    int hash_size = max_value + 1;

    for (int i = 0; i < hash_size; i++) {
        hash_map[i] = 0;
    }

    for (int i = 0; i < lines; i++) {
        hash_map[raw_numbers[i]] ++;
    }

    // Now linearly search through the hash map 3 times to find the largest value
    // Save the index and set its value to 0

    int min_values[3];
    for (int j = 0; j < 3; j++) {
        int cur_min = 1000;
        int cur_min_index = 0;
        for (int i = 0; i < hash_size; i++) {
            if (hash_map[i] < cur_min && hash_map[i] != 0) {
                cur_min = hash_map[i];
                cur_min_index = i;
            }
        }
        min_values[j] = cur_min_index;
        hash_map[cur_min_index] = 0;
    }

    fclose(f);

    // Print
    printf("%dx%dx%d=%d\n", min_values[0],min_values[1],min_values[2],min_values[0]*min_values[1]*min_values[2]);


    return 0;
}
