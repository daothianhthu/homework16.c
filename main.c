#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 50000
#define MAX_NAME 100
#define MAX_K 1000

typedef struct {
    int id;
    char name[MAX_NAME];
    char gender[10];
    int korean;
    int english;
    int math;
} Student;

// Functions implemented in the other .c files.
int readCSV(Student students[]);
void printStudent(Student s);

int sequentialSearch(Student a[], int n, char key[],
                     long long *comparisons,
                     int showResult, int foundIDs[]);

void quickSort(Student a[], int low, int high,
               long long *comparisons);

int binarySearch(Student a[], int n, char key[],
                 long long *comparisons, int foundIDs[]);

int checkResults(int seqIDs[], int binIDs[],
                 int seqCount, int binCount);

int main(void) {
    // Allocate memory for original and sorted student arrays.
    Student *students = malloc(MAX_STUDENTS * sizeof(Student));
    Student *sortedStudents = malloc(MAX_STUDENTS * sizeof(Student));

    if (students == NULL || sortedStudents == NULL) {
        printf("Memory allocation failed!\n");
        free(students);
        free(sortedStudents);
        return 1;
    }

    // Read CSV file.
    int n = readCSV(students);

    if (n == 0) {
        free(students);
        free(sortedStudents);
        return 1;
    }

    printf("Total students: %d\n", n);

    // Input a student name.
    char key[MAX_NAME];

    printf("\nEnter student name: ");
    if (fgets(key, sizeof(key), stdin) == NULL) {
        free(students);
        free(sortedStudents);
        return 1;
    }
    key[strcspn(key, "\r\n")] = '\0';

    // Allocate arrays to compare the IDs returned by both searches.
    int *seqIDs = malloc((size_t)n * sizeof(int));
    int *binIDs = malloc((size_t)n * sizeof(int));

    if (seqIDs == NULL || binIDs == NULL) {
        printf("Memory allocation failed!\n");
        free(students);
        free(sortedStudents);
        free(seqIDs);
        free(binIDs);
        return 1;
    }

    // 1. Sequential Search.
    long long sequentialCount = 0;
    int foundSequential = sequentialSearch(
        students, n, key, &sequentialCount, 1, seqIDs
    );

    // 2. Copy original data and perform Quick Sort once.
    memcpy(sortedStudents, students, (size_t)n * sizeof(Student));

    long long quickCount = 0;
    quickSort(sortedStudents, 0, n - 1, &quickCount);

    // 3. Binary Search.
    long long binaryCount = 0;
    int foundBinary = binarySearch(
        sortedStudents, n, key, &binaryCount, binIDs
    );

    // 4. Verify that both search methods return the same student IDs.
    if (checkResults(seqIDs, binIDs, foundSequential, foundBinary)) {
        printf("Search results are MATCHING!\n");
    } else {
        printf("Warning: Search results do not match!\n");
    }

    // 5. Experiment with different K values.
    int K_values[] = {10, 50, 100, 200, 500, 1000};
    char searchNames[MAX_K][MAX_NAME];

    // Generate the same search-name list for both methods.
    for (int i = 0; i < MAX_K; i++) {
        if (i % 5 == 4) {
            snprintf(searchNames[i], MAX_NAME, "NOT_FOUND_%d", i);
        } else {
            strcpy(searchNames[i], students[(i * 31) % n].name);
        }
    }

    // 6. Print comparison results.
    printf("\nComparison Results\n\n");
    printf("%-8s %-16s %-20s\n",
           "K", "Sequential", "Quick + Binary");
    printf("--------------------------------------\n");

    for (int k = 0; k < 6; k++) {
        int K = K_values[k];

        long long seqTotal = 0;
        long long binTotal = quickCount;

        for (int i = 0; i < K; i++) {
            long long seqCount = 0;
            long long binCount = 0;

            sequentialSearch(
                students, n, searchNames[i],
                &seqCount, 0, NULL
            );

            binarySearch(
                sortedStudents, n, searchNames[i],
                &binCount, NULL
            );

            seqTotal += seqCount;
            binTotal += binCount;
        }

        printf("%-8d %-16lld %-20lld\n",
               K, seqTotal, binTotal);
    }

    printf("\nQuick Sort initial comparisons: %lld\n", quickCount);
    printf("\nExperiment completed!\n");

    // Release allocated memory.
    free(students);
    free(sortedStudents);
    free(seqIDs);
    free(binIDs);

    return 0;
}
