#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

int main(void) {
    char FILENAME[10] = "in/d2.txt";
    FILE *f = fopen(FILENAME, "r");
    if (f == NULL) {
        perror(FILENAME);   // prints the reason, e.g. "No such file or directory"
        return 1;
    }

    char line[1000];
    fgets(line, sizeof line, f);
    size_t n = strlen(line);
    //printf("%s\n", line);

    fclose(f);

    char program[1000] = {0};
    // Create lookup array
    program['r'] = 0;
    program['o'] = 1;
    program['y'] = 2;
    program['g'] = 3;
    program['b'] = 4;
    program['v'] = 5;

    int dist = 0;
    int pos = 0;
    int cmd = 0;
    int diff = 0;

    // Switch to go from part one to part 2 and back
    int part = 2;

    // Part 2 variables:

    if (part == 1) {
        // Calculate distance of existing program
        for (size_t i = 0; i< n; i++) {
            cmd = program[line[i]];
            diff = cmd - pos;
            if (diff == 0) {dist = dist +6;} 
            else if (diff < 0) {dist = dist + 6 + diff;}
            else {dist = dist + diff;}
            pos = cmd;
        }
        printf("Distance traveled: %d\n", dist);}
    else {
        // Part 2: Re-arrange the program to maximize the distance
        // No need to re-arrange, all steps are worth 6 except the switching
        // which are only worth 5.
        printf("Distance traveled: %d\n", 6*n-5);

    }

    


}