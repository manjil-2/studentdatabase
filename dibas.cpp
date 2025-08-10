#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.txt"

// Structure to store student details
struct Student {
    int id;
    char name[50];
    int age;
    char course[50];
};

// Function prototypes
void addStudent();
void viewStudents();
void searchStudent();
void deleteStudent();

int main() {
    int choice;

    while (1) {
        printf("\nStudent Management System\n");
        printf("1. Add Student\n");
        printf("2. View Students\n");
        printf("3. Search Student\n");
        printf("4. Delete Student\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

// Function to add a student
void addStudent() {
    FILE *file = fopen(FILE_NAME, "a");
    if (!file) {
        printf("Error opening file!\n");
        return;
    }

    struct Student s;
    printf("\nEnter Student ID: ");
    scanf("%d", &s.id);
    getchar();
    printf("Enter Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0; // Remove newline
    printf("Enter Age: ");
    scanf("%d", &s.age);
    getchar();
    printf("Enter Course: ");
    fgets(s.course, sizeof(s.course), stdin);
    s.course[strcspn(s.course, "\n")] = 0; // Remove newline

    // Write to file using fprintf
    fprintf(file, "%d,%s,%d,%s\n", s.id, s.name, s.age, s.course);

    fclose(file);
    printf("Student added successfully!\n");
}

// Function to view all students
void viewStudents() {
    FILE *file = fopen(FILE_NAME, "r");
    if (!file) {
        printf("No records found!\n");
        return;
    }

    struct Student s;
    printf("\nID\tName\t\tAge\tCourse\n");
    printf("-----------------------------------------\n");

    // Read data using fscanf
    while (fscanf(file, "%d,%49[^,],%d,%49[^\n]\n", &s.id, s.name, &s.age, s.course) != EOF) {
        printf("%d\t%-15s\t%d\t%s\n", s.id, s.name, s.age, s.course);
    }

    fclose(file);
}

// Function to search for a student
void searchStudent() {
    FILE *file = fopen(FILE_NAME, "r");
    if (!file) {
        printf("No records found!\n");
        return;
    }

    int searchId, found = 0;
    struct Student s;
    printf("\nEnter Student ID to search: ");
    scanf("%d", &searchId);

    while (fscanf(file, "%d,%49[^,],%d,%49[^\n]\n", &s.id, s.name, &s.age, s.course) != EOF) {
        if (s.id == searchId) {
            printf("\nStudent Found:\n");
            printf("ID: %d\nName: %s\nAge: %d\nCourse: %s\n", s.id, s.name, s.age, s.course);
            found = 1;
            break;
        }
    }

    if (!found) printf("Student not found!\n");

    fclose(file);
}

// Function to delete a student
void deleteStudent() {
    FILE *file = fopen(FILE_NAME, "r");
    if (!file) {
        printf("No records found!\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");
    int deleteId, found = 0;
    struct Student s;

    printf("\nEnter Student ID to delete: ");
    scanf("%d", &deleteId);

    while (fscanf(file, "%d,%49[^,],%d,%49[^\n]\n", &s.id, s.name, &s.age, s.course) != EOF) {
        if (s.id == deleteId) {
            found = 1;
        } else {
            fprintf(temp, "%d,%s,%d,%s\n", s.id, s.name, s.age, s.course);
        }
    }

    fclose(file);
    fclose(temp);
    remove(FILE_NAME);
    rename("temp.txt", FILE_NAME);

    if (found)
        printf("Student deleted successfully!\n");
    else
        printf("Student not found!\n");
}
