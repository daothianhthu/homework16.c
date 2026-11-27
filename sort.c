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

// Swap two student records.
void swap(Student *a, Student *b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

// Partition the array using the last student's name as the pivot.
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

// Quick Sort by student name.
void quickSort(Student a[], int low, int high,
               long long *comparisons) {
    if (low < high) {
        int pi = partition(a, low, high, comparisons);
        quickSort(a, low, pi - 1, comparisons);
        quickSort(a, pi + 1, high, comparisons);
    }
}
