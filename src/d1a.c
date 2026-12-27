#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int imax(const int a[], int n);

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
    int total = 1;
    int idmax;
    int i;
    for (i=0; i<3; i++) {
        idmax = imax(counts, 1000);
        total = total * idmax;
        counts[idmax] = 0;
    }
    printf("Answer: %d\n", total);
    return 0;
}

int imax(const int a[], int n) {
    int i = 0;
    int imax = i;
    while (i < n) {
        if (a[i] > a[imax]) {imax = i;}
        i++;
    }
    return imax;
}