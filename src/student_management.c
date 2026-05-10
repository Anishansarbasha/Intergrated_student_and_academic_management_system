#include <stdio.h>
#include <string.h>

#define MAX 50
#define SUBJECTS 5

struct Student {
    int rollNo;
    char name[30];
    char department[20];
    int year;
    int marks[SUBJECTS];
    int total;
    float average;
    char grade;
};

struct Student s[MAX];
int count = 0;

/* Function Prototypes */
void addStudent();
void enterMarks();
void calculateResult(int index);
void displayStudents();
void searchStudent();
void loadStudents();
void saveAllStudents();

int main() {
    int choice;

    /* Load existing student data from text file */
    loadStudents();

    do {
        printf("\n====================================\n");
        printf(" STUDENT & ACADEMIC MANAGEMENT SYSTEM\n");
        printf("====================================\n");
        printf("1. Add Student\n");
        printf("2. Enter Marks\n");
        printf("3. Display All Students\n");
        printf("4. Search Student\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                addStudent();
                break;
            case 2:
                enterMarks();
                break;
            case 3:
                displayStudents();
                break;
            case 4:
                searchStudent();
                break;
            case 5:
                saveAllStudents();
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while(choice != 5);

    return 0;
}

/* Load students from text file */
void loadStudents() {
    FILE *fp = fopen("students.txt", "r");
    int j;

    if (fp == NULL)
        return;   // File does not exist first time

    while (fscanf(fp, "%d %s %s %d",
           &s[count].rollNo,
           s[count].name,
           s[count].department,
           &s[count].year) != EOF) {

        for (j = 0; j < SUBJECTS; j++) {
            fscanf(fp, "%d", &s[count].marks[j]);
        }

        fscanf(fp, "%d %f %c",
               &s[count].total,
               &s[count].average,
               &s[count].grade);

        count++;
    }
    fclose(fp);
}

/* Save all students to text file */
void saveAllStudents() {
    FILE *fp = fopen("students.txt", "w");
    int i, j;

    for (i = 0; i < count; i++) {
        fprintf(fp, "%d %s %s %d ",
                s[i].rollNo,
                s[i].name,
                s[i].department,
                s[i].year);

        for (j = 0; j < SUBJECTS; j++) {
            fprintf(fp, "%d ", s[i].marks[j]);
        }

        fprintf(fp, "%d %.2f %c\n",
                s[i].total,
                s[i].average,
                s[i].grade);
    }
    fclose(fp);
}

void addStudent() {
    if (count >= MAX) {
        printf("Student limit reached!\n");
        return;
    }

    printf("\nEnter Roll Number: ");
    scanf("%d", &s[count].rollNo);

    printf("Enter Name: ");
    scanf(" %[^\n]", s[count].name);

    printf("Enter Department: ");
    scanf(" %[^\n]", s[count].department);

    printf("Enter Year: ");
    scanf("%d", &s[count].year);

    /* Initialize academic values */
    s[count].total = 0;
    s[count].average = 0.0;
    s[count].grade = '-';

    count++;
    saveAllStudents();

    printf("Student added successfully!\n");
}

void enterMarks() {
    int roll, i, j;

    printf("\nEnter Roll Number: ");
    scanf("%d", &roll);

    for (i = 0; i < count; i++) {
        if (s[i].rollNo == roll) {
            for (j = 0; j < SUBJECTS; j++) {
                printf("Enter mark %d: ", j + 1);
                scanf("%d", &s[i].marks[j]);
            }
            calculateResult(i);
            saveAllStudents();
            printf("Marks entered successfully!\n");
            return;
        }
    }
    printf("Student not found!\n");
}

void calculateResult(int index) {
    int j;
    s[index].total = 0;

    for (j = 0; j < SUBJECTS; j++) {
        s[index].total += s[index].marks[j];
    }

    s[index].average = s[index].total / (float)SUBJECTS;

    if (s[index].average >= 80)
        s[index].grade = 'A';
    else if (s[index].average >= 60)
        s[index].grade = 'B';
    else if (s[index].average >= 40)
        s[index].grade = 'C';
    else
        s[index].grade = 'F';
}

void displayStudents() {
    int i;

    if (count == 0) {
        printf("No student records found.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        printf("\n------------------------------\n");
        printf("Roll No    : %d\n", s[i].rollNo);
        printf("Name       : %s\n", s[i].name);
        printf("Department : %s\n", s[i].department);
        printf("Year       : %d\n", s[i].year);
        printf("Total      : %d\n", s[i].total);
        printf("Average    : %.2f\n", s[i].average);
        printf("Grade      : %c\n", s[i].grade);
    }
}

void searchStudent() {
    int roll, i;

    printf("\nEnter Roll Number to search: ");
    scanf("%d", &roll);

    for (i = 0; i < count; i++) {
        if (s[i].rollNo == roll) {
            printf("\nStudent Found!\n");
            printf("Name: %s\n", s[i].name);
            printf("Department: %s\n", s[i].department);
            printf("Grade: %c\n", s[i].grade);
            return;
        }
    }
    printf("Student not found!\n");
}

