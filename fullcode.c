
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ==========================================
// 1. CONSTANTS AND STRUCTURE
// ==========================================

#define MAX_STUDENTS 50000
#define MAX_NAME 100
#define MAX_LINE 512
#define MAX_K 1000

typedef struct {
    int id;
    char name[MAX_NAME];
    char gender[10];
    int korean;
    int english;
    int math;
} Student;


// ==========================================
// 2. READ CSV FILE
// ==========================================

int readCSV(Student students[]) {
    FILE *fp = fopen("dataset_id_ascending (1).csv", "r");

    if (fp == NULL) {
        printf("Cannot open CSV file!\n");
        return 0;
    }

    char line[MAX_LINE];
    int n = 0;

    // Skip header
    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        return 0;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        char *token;

        token = strtok(line, ",");
        if (token == NULL) continue;
        students[n].id = atoi(token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strncpy(students[n].name, token, MAX_NAME - 1);
        students[n].name[MAX_NAME - 1] = '\0';

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strncpy(students[n].gender, token, 9);
        students[n].gender[9] = '\0';

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        students[n].korean = atoi(token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        students[n].english = atoi(token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        students[n].math = atoi(token);

        students[n].name[strcspn(students[n].name, "\r\n")] = '\0';
        students[n].gender[strcspn(students[n].gender, "\r\n")] = '\0';

        n++;

        if (n >= MAX_STUDENTS) break;
    }

    fclose(fp);
    return n;
}


// ==========================================
// 3. PRINT STUDENT INFORMATION
// ==========================================

void printStudent(Student s) {
    printf("ID      : %d\n", s.id);
    printf("Name    : %s\n", s.name);
    printf("Gender  : %s\n", s.gender);
    printf("Korean  : %d\n", s.korean);
    printf("English : %d\n", s.english);
    printf("Math    : %d\n", s.math);

    printf("Total   : %d\n\n",
           s.korean + s.english + s.math);
}


// ==========================================
// 4. SEQUENTIAL SEARCH
// ==========================================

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


// ==========================================
// 5. SWAP STUDENTS
// ==========================================

void swap(Student *a, Student *b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}


// ==========================================
// 6. QUICK SORT - PARTITION
// ==========================================

int partition(Student a[], int low, int high,
              long long *comparisons) {

    char pivot[MAX_NAME];
    strcpy(pivot, a[high].name);

    int i = low - 1;

    for (int j = low; j < high; j++) {

        (*comparisons)++;

        if (strcmp(a[j].name, pivot) <= 0) {
            i++;
            swap(&a[i], &a[j]);
        }
    }

    swap(&a[i + 1], &a[high]);

    return i + 1;
}


// ==========================================
// 7. QUICK SORT
// ==========================================

void quickSort(Student a[], int low, int high,
               long long *comparisons) {

    if (low < high) {

        int pi = partition(a, low, high, comparisons);

        quickSort(a, low, pi - 1, comparisons);
        quickSort(a, pi + 1, high, comparisons);
    }
}


// ==========================================
// 8. BINARY SEARCH
// ==========================================

int binarySearch(Student a[], int n, char key[],
                 long long *comparisons, int foundIDs[]) {

    int left = 0;
    int right = n;

    // Find the first position >= key
    while (left < right) {

        int mid = left + (right - left) / 2;

        (*comparisons)++;

        if (strcmp(a[mid].name, key) < 0) {
            left = mid + 1;
        }
        else {
            right = mid;
        }
    }

    // Check all students with the same name
    int found = 0;

    for (int i = left; i < n; i++) {

        (*comparisons)++;

        if (strcmp(a[i].name, key) == 0) {

            if (foundIDs != NULL) {
                foundIDs[found] = a[i].id;
            }

            found++;
        }
        else {
            break;
        }
    }

    return found;
}


// ==========================================
// 9. CHECK SEARCH RESULTS
// ==========================================

int checkResults(int seqIDs[], int binIDs[],
                 int seqCount, int binCount) {

    if (seqCount != binCount) {
        return 0;
    }

    for (int i = 0; i < binCount; i++) {

        int found = 0;

        for (int j = 0; j < seqCount; j++) {

            if (binIDs[i] == seqIDs[j]) {
                found = 1;
                break;
            }
        }

        if (!found) {
            return 0;
        }
    }

    return 1;
}


// ==========================================
// 10. MAIN FUNCTION
// ==========================================

int main() {

    // Allocate memory
    Student *students = malloc(MAX_STUDENTS * sizeof(Student));
    Student *sortedStudents = malloc(MAX_STUDENTS * sizeof(Student));

    if (students == NULL || sortedStudents == NULL) {
        printf("Memory allocation failed!\n");

        free(students);
        free(sortedStudents);

        return 1;
    }


    // Read CSV
    int n = readCSV(students);

    if (n == 0) {
        free(students);
        free(sortedStudents);
        return 1;
    }

    printf("Total students: %d\n", n);


    // Input student name
    char key[MAX_NAME];

    printf("\nEnter student name: ");

    if (fgets(key, sizeof(key), stdin) == NULL) {
        free(students);
        free(sortedStudents);
        return 1;
    }

    key[strcspn(key, "\r\n")] = '\0';


    // Allocate ID arrays
    int *seqIDs = malloc(n * sizeof(int));
    int *binIDs = malloc(n * sizeof(int));

    if (seqIDs == NULL || binIDs == NULL) {
        printf("Memory allocation failed!\n");

        free(students);
        free(sortedStudents);
        free(seqIDs);
        free(binIDs);

        return 1;
    }


    // --------------------------------------
    // A. SEQUENTIAL SEARCH
    // --------------------------------------

    long long sequentialCount = 0;

    int foundSequential = sequentialSearch(
        students, n, key,
        &sequentialCount, 1, seqIDs
    );


    // --------------------------------------
    // B. QUICK SORT
    // --------------------------------------

    memcpy(sortedStudents, students, n * sizeof(Student));

    long long quickCount = 0;

    quickSort(
        sortedStudents, 0, n - 1, &quickCount
    );


    // --------------------------------------
    // C. BINARY SEARCH
    // --------------------------------------

    long long binaryCount = 0;

    int foundBinary = binarySearch(
        sortedStudents, n, key,
        &binaryCount, binIDs
    );


    // --------------------------------------
    // D. CHECK RESULTS
    // --------------------------------------

    if (checkResults(seqIDs, binIDs,
                     foundSequential, foundBinary)) {

        printf("Search results are MATCHING!\n");
    }
    else {
        printf("Warning: Search results do not match!\n");
    }


    // --------------------------------------
    // E. EXPERIMENT WITH DIFFERENT K
    // --------------------------------------

    int K_values[] = {10, 50, 100, 200, 500, 1000};

    char searchNames[MAX_K][MAX_NAME];


    // Generate search names
    for (int i = 0; i < MAX_K; i++) {

        if (i % 5 == 4) {
            sprintf(searchNames[i], "NOT_FOUND_%d", i);
        }
        else {
            strcpy(searchNames[i],
                   students[(i * 31) % n].name);
        }
    }


    // --------------------------------------
    // F. COMPARISON RESULTS
    // --------------------------------------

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


    // --------------------------------------
    // G. INITIAL QUICK SORT COMPARISONS
    // --------------------------------------

    printf("\nQuick Sort initial comparisons: %lld\n",
           quickCount);

    printf("\nExperiment completed!\n");


    // --------------------------------------
    // H. FREE MEMORY
    // --------------------------------------

    free(students);
    free(sortedStudents);
    free(seqIDs);
    free(binIDs);

    return 0;
}
