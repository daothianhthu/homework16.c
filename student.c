#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 50000
#define MAX_NAME 100
#define MAX_LINE 512

typedef struct {
    int id;
    char name[MAX_NAME];
    char gender[10];
    int korean;
    int english;
    int math;
} Student;

// Read student data from the CSV file.
int readCSV(Student students[]) {
    FILE *fp = fopen("dataset_id_ascending (1).csv", "r");

    if (fp == NULL) {
        printf("Cannot open CSV file!\n");
        return 0;
    }

    char line[MAX_LINE];
    int n = 0;

    // Skip the header.
    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        return 0;
    }

    while (n < MAX_STUDENTS && fgets(line, sizeof(line), fp) != NULL) {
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
        strncpy(students[n].gender, token, sizeof(students[n].gender) - 1);
        students[n].gender[sizeof(students[n].gender) - 1] = '\0';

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
    }

    fclose(fp);
    return n;
}

// Print one student's information.
void printStudent(Student s) {
    printf("ID      : %d\n", s.id);
    printf("Name    : %s\n", s.name);
    printf("Gender  : %s\n", s.gender);
    printf("Korean  : %d\n", s.korean);
    printf("English : %d\n", s.english);
    printf("Math    : %d\n", s.math);
    printf("Total   : %d\n\n", s.korean + s.english + s.math);
}
