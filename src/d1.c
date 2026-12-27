#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

int main(void) {
    FILE *f = fopen("in/d1a.txt", "r");
    if (f == NULL) {
        perror("in/d1a.txt");   // prints the reason, e.g. "No such file or directory"
        return 1;
    }

    char line[256];
    int counts[1000] = {0};
    while (fgets(line, sizeof line, f) != NULL) {
        line[strcspn(line, "\n")] = '\0';   // strip the newline
        // Count how often each ID is seen
        counts[strtol(line, NULL, 10)]++;
    }
    fclose(f);

    // Find the three max IDs and multiply them together
    int idmax = 0;
    int idmin = 0;
    int iid;
    int ansmax = 1;
    int ansmin = 1;
    int LOWEST;

    for (int iloop=0; iloop<3; iloop++) {
        iid = 0;
        LOWEST = INT_MAX;
        while (iid < 1000) {
            if (counts[iid] > counts[idmax]) {idmax = iid;}
            if (counts[iid] < LOWEST && counts[iid] > 0) {idmin = iid; LOWEST = counts[iid];}
            iid++;
        }
        ansmax = ansmax * idmax;
        ansmin = ansmin * idmin;
        counts[idmax] = 0;
        counts[idmin] = 0;
    }
    printf("Max answer: %d\n", ansmax);
    printf("Min answer: %d\n", ansmin);
    return 0;
}
