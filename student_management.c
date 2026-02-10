#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define MAX_STUDENTS 100
#define FILENAME "students.dat"


struct Student {
    int id;
    char name[50];
    char department[30];
    float gpa;
};


struct Student students[MAX_STUDENTS];
int studentCount = 0;


void displayMenu();
int findStudentIndexById(struct Student *students, int count, int id);
void loadFromFile(struct Student *students, int *count, const char *filename);
void saveToFile(struct Student *students, int count, const char *filename);
void addStudent(struct Student *students, int *count);
void displayAllStudents(const struct Student *students, int count);
void searchStudent(const struct Student *students, int count);
void updateStudent(struct Student *students, int count);
void deleteStudent(struct Student *students, int *count);


int main() {
    int choice;

    loadFromFile(students, &studentCount, FILENAME);

    do {
        displayMenu();
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = -1;
        } else {
            while (getchar() != '\n');
        }

        switch (choice) {
            case 1:
                loadFromFile(students, &studentCount, FILENAME);
                break;
            case 2:
                addStudent(students, &studentCount);
                break;
            case 3:
                displayAllStudents(students, studentCount);
                break;
            case 4:
                searchStudent(students, studentCount);
                break;
            case 5:
                updateStudent(students, studentCount);
                break;
            case 6:
                deleteStudent(students, &studentCount);
                break;
            case 7:
                saveToFile(students, studentCount, FILENAME);
                break;
            case 0:
                printf("\nExiting program. Please ensure you have saved your changes (Option 7).\n");
                break;
            default:
                printf("\nInvalid choice. Please enter a number between 0 and 7.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}


void displayMenu() {
    printf("\n=== Student Record Management System ===\n");
    printf("1. Load records from file\n");
    printf("2. Add new student\n");
    printf("3. Display all students\n");
    printf("4. Search student by ID\n");
    printf("5. Update student information\n");
    printf("6. Delete student\n");
    printf("7. Save records to file\n");
    printf("0. Exit\n");
    printf("Enter your choice: ");
}

int findStudentIndexById(struct Student *students, int count, int id) {
    for (int i = 0; i < count; i++) {
        if ((students + i)->id == id) {
            return i;
        }
    }
    return -1;
}

void loadFromFile(struct Student *students, int *count, const char *filename) {
    FILE *file = fopen(filename, "rb");

    if (file == NULL) {
        printf("Record file not found (%s). Starting with an empty list.\n", filename);
        *count = 0;
        return;
    }

    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);

    int numRecords = (int)(fileSize / sizeof(struct Student));
    int recordsToRead = (numRecords < MAX_STUDENTS) ? numRecords : MAX_STUDENTS;
    
    size_t recordsRead = fread(students, sizeof(struct Student), recordsToRead, file);

    *count = (int)recordsRead;

    fclose(file);
    printf("\n%d records successfully loaded from file.\n", *count);
}

void saveToFile(struct Student *students, int count, const char *filename) {
    FILE *file = fopen(filename, "wb");

    if (file == NULL) {
        printf("Error: Could not open file for writing.\n");
        return;
    }
    
    size_t recordsWritten = fwrite(students, sizeof(struct Student), count, file);
    
    if (recordsWritten == count) {
        printf("\nRecords saved successfully to %s.\n", filename);
    } else {
        printf("\nError: Could not write all records to file.\n");
    }


    fclose(file);
}

void addStudent(struct Student *students, int *count) {
    if (*count >= MAX_STUDENTS) {
        printf("Array is full. Cannot add new record.\n");
        return;
    }

    struct Student newStudent;
    int idCheck;

    printf("Enter New Student Details:\n");
    
    do {
        printf("ID: ");
        if (scanf("%d", &idCheck) != 1) {
            printf("Invalid ID input. Please try again.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        if (findStudentIndexById(students, *count, idCheck) != -1) {
            printf("Error: This ID already exists. Please enter a unique ID.\n");
        } else {
            newStudent.id = idCheck;
            break;
        }
    } while (1);

    printf("Name (max 49 chars): ");
    fgets(newStudent.name, 50, stdin);
    newStudent.name[strcspn(newStudent.name, "\n")] = 0;

    printf("Department (max 29 chars): ");
    fgets(newStudent.department, 30, stdin);
    newStudent.department[strcspn(newStudent.department, "\n")] = 0;

    printf("GPA: ");
    if (scanf("%f", &newStudent.gpa) != 1) {
        printf("Invalid GPA input. Record addition aborted.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');
    
    students[*count] = newStudent;
    (*count)++;

    printf("\nStudent record successfully added.\n");
}

void displayAllStudents(const struct Student *students, int count) {
    if (count == 0) {
        printf("\nNo records available.\n");
        return;
    }

    printf("\n=== All Student Records ===\n");
    printf("%-5s | %-20s | %-15s | %-5s\n", "ID", "Name", "Department", "GPA");
    printf("----------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-5d | %-20s | %-15s | %-.2f\n", 
               (students + i)->id, 
               (students + i)->name, 
               (students + i)->department, 
               (students + i)->gpa);
    }
}

void searchStudent(const struct Student *students, int count) {
    int id;
    printf("Enter student ID to search: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    int index = findStudentIndexById((struct Student *)students, count, id);

    if (index != -1) {
        printf("\nStudent Record Found:\n");
        printf("ID: %d\n", students[index].id);
        printf("Name: %s\n", students[index].name);
        printf("Department: %s\n", students[index].department);
        printf("GPA: %.2f\n", students[index].gpa);
    } else {
        printf("Student not found.\n");
    }
}

void updateStudent(struct Student *students, int count) {
    int id;
    printf("Enter student ID to update: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    int index = findStudentIndexById(students, count, id);

    if (index != -1) {
        printf("\nStudent found. Current information:\n");
        printf("1. Name: %s\n", students[index].name);
        printf("2. Department: %s\n", students[index].department);
        printf("3. GPA: %.2f\n", students[index].gpa);
        
        int choice;
        printf("Select field to update (1: Name, 2: Department, 3: GPA, 0: Cancel): ");
        if (scanf("%d", &choice) != 1) {
             while (getchar() != '\n');
             printf("Invalid selection.\n");
             return;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                printf("Enter new Name: ");
                fgets(students[index].name, 50, stdin);
                students[index].name[strcspn(students[index].name, "\n")] = 0;
                break;
            case 2:
                printf("Enter new Department: ");
                fgets(students[index].department, 30, stdin);
                students[index].department[strcspn(students[index].department, "\n")] = 0;
                break;
            case 3:
                printf("Enter new GPA (Current: %.2f): ", students[index].gpa);
                if (scanf("%f", &students[index].gpa) != 1) {
                    printf("Invalid GPA input. Update aborted.\n");
                    while (getchar() != '\n');
                    return;
                }
                while (getchar() != '\n');
                break;
            case 0:
                printf("Update cancelled.\n");
                return;
            default:
                printf("Invalid field selection.\n");
                return;
        }

        printf("Record updated successfully.\n");
    } else {
        printf("Student not found.\n");
    }
}

void deleteStudent(struct Student *students, int *count) {
    int id;
    printf("Enter student ID to delete: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    int index = findStudentIndexById(students, *count, id);

    if (index != -1) {
        if (index != *count - 1) {
            students[index] = students[*count - 1];
        }
        (*count)--;
        printf("Record deleted successfully.\n");
    } else {
        printf("Student not found.\n");
    }
}