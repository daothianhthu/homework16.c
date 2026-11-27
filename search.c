#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 100

typedef struct {
    int id;
    char name[MAX_NAME];
    char gender[10];
    int korean;
    int english;
    int math;
} Student;

void printStudent(Student s);

// Sequential Search.
int sequentialSearch(Student a[], int n, char key[],
                     long long *comparisons,
                     int showResult, int foundIDs[]) {
    int found = 0;

    for (int i = 0; i < n; i++) {
        (*comparisons)++;

        if (strcmp(a[i].name, key) == 0) {
            if (foundIDs != NULL) {
                foundIDs[found] = a[i].id;
            }

            if (showResult) {
                if (found == 0) {
                    printf("\nSearch Result\n\n");
                }
                printStudent(a[i]);
            }
            found++;
        }
    }

    if (showResult && found == 0) {
        printf("\nSearch Result\n");
        printf("No student found!\n");
    }

    return found;
}

// Binary Search: find the first position whose name is >= key,
// then collect every student with the matching name.
int binarySearch(Student a[], int n, char key[],
                 long long *comparisons, int foundIDs[]) {
    int left = 0;
    int right = n;

    while (left < right) {
        int mid = left + (right - left) / 2;
        (*comparisons)++;

        if (strcmp(a[mid].name, key) < 0) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }

    int found = 0;

    for (int i = left; i < n; i++) {
        (*comparisons)++;

        if (strcmp(a[i].name, key) == 0) {
            if (foundIDs != NULL) {
                foundIDs[found] = a[i].id;
            }
            found++;
        } else {
            break;
        }
    }

    return found;
}

// Check that both methods return the same IDs, including duplicates.
int checkResults(int seqIDs[], int binIDs[],
                 int seqCount, int binCount) {
    if (seqCount != binCount) {
        return 0;
    }

    int *used = calloc((size_t)seqCount, sizeof(int));
    if (used == NULL && seqCount > 0) {
        return 0;
    }

    for (int i = 0; i < binCount; i++) {
        int matched = 0;

        for (int j = 0; j < seqCount; j++) {
            if (!used[j] && binIDs[i] == seqIDs[j]) {
                used[j] = 1;
                matched = 1;
                break;
            }
        }

        if (!matched) {
            free(used);
            return 0;
        }
    }

    free(used);
    return 1;
}
