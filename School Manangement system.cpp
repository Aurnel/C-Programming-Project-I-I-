#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 50
#define CSV_FILE "students.csv"

// Structure to store student data
typedef struct Student {
    int rollNumber;
    char firstName[MAX_NAME_LENGTH];
    char course[MAX_NAME_LENGTH];
} Student;

Student students[MAX_STUDENTS];
int studentCount = 0; // Current number of students

// Function prototypes
void writeToCSV();
void readFromCSV();
void addStudent();
void deleteStudent();
void updateStudent();
void countStudents();
void printRecords();
void showMenu();
void handleChoice(int choice);
void sortStudents();
void findStudent();
int dummy = 0;
// Main function
int main() {
    readFromCSV(); // Load existing records from the CSV file
    char command[50];
    int choice = 0;
    if(dummy == 0)
    {
    	showMenu();
	}
	dummy ++;
    do {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0'; // strcspn returns index of "\n" and the following statement eradicated new line from the string (command)
        strlwr(command);
        // Parse command
        if (strcmp(command, "add") == 0) {
            choice = 1;
        } else if (strcmp(command, "delete") == 0) {
            choice = 2;
        } else if (strcmp(command, "update") == 0) {
            choice = 3;
        } else if (strcmp(command, "count")== 0) {
            choice = 4;
        } else if (strcmp(command, "print file") == 0) {
            choice = 5;
        } else if (strcmp(command, "exit file") == 0) {
            choice = 6;
        } else if (strcmp(command, "help") == 0) {
            choice = 7;
        } else if (strcmp(command, "sort") == 0) {
            choice = 8;
        } else if (strcmp(command, "find") == 0) {
            choice = 9;
		} else {
            printf("Invalid command. Please try again.\n");
            continue;
        }

        handleChoice(choice);
    } while (choice != 6);

    return 0;
}

// Function to display the menu
void showMenu() {
    printf("\n--- School Management System ---\n");
    printf("Available commands:\n");
    printf("1. Add - Add a new student\n");
    printf("2. Delete - Delete a student by roll number\n");
    printf("3. Update - Update student details\n");
    printf("4. Count - Display the total number of students\n");
    printf("5. Print file - Display all student records\n");
    printf("6. Sort - Sort student records\n");
    printf("7. Find - Find a student by roll number\n");
    printf("8. Exit file - Exit the program\n");
    printf("9. Help - Display Commands\n");
    printf("---------------------------------\n");
}


// Function to handle menu choices
void handleChoice(int choice) {
    switch (choice) {
        case 1: addStudent(); break;
        case 2: deleteStudent(); break;
        case 3: updateStudent(); break;
        case 4: countStudents(); break;
        case 5: printRecords(); break;
        case 6: printf("Exiting program. Goodbye!\n"); break;
        case 7: showMenu(); break;
        case 8: sortStudents();break;
        case 9: findStudent(); break;
        default: printf("Invalid choice. Please try again.\n");
    }
}

// Function to write student records to the CSV file
void writeToCSV() {
    FILE *file = fopen(CSV_FILE, "w");
    if (!file) {
        printf("Error: Could not open file for writing.\n");
        return;
    }
    for (int i = 0; i < studentCount; i++) {
        fprintf(file, "%d,%s,%s\n", students[i].rollNumber, students[i].firstName, students[i].course);
    }
    fclose(file);
}

// Function to read student records from the CSV file
void readFromCSV() {
    FILE *file = fopen(CSV_FILE, "r");
    if (!file) {
        printf("No previous records found. Starting fresh.\n");
        return;
    }

    char line[150];
    while (fgets(line, sizeof(line), file) && studentCount < MAX_STUDENTS) {
        sscanf(line, "%d,%49[^,],%49[^,\n]", &students[studentCount].rollNumber,
               students[studentCount].firstName, students[studentCount].course);
        studentCount++;
    }
    fclose(file);
}

// Function to add a new student
void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        printf("Error: Maximum number of students reached.\n");
        return;
    }

    printf("Enter Roll Number: ");
    scanf("%d", &students[studentCount].rollNumber);
    getchar(); // Consume the leftover newline
    printf("Enter First Name: ");
    fgets(students[studentCount].firstName, sizeof(students[studentCount].firstName), stdin);
    students[studentCount].firstName[strcspn(students[studentCount].firstName, "\n")] = '\0';
    printf("Enter Course: ");
    fgets(students[studentCount].course, sizeof(students[studentCount].course), stdin);
    students[studentCount].course[strcspn(students[studentCount].course, "\n")] = '\0';

    studentCount++;
    writeToCSV(); // Update CSV file
    printf("Student added successfully!\n");
}

// Function to delete a student
void deleteStudent() {
    int rollNumber;
    printf("Enter Roll Number to delete: ");
    scanf("%d", &rollNumber);

    for (int i = 0; i < studentCount; i++) {
        if (students[i].rollNumber == rollNumber) {
            for (int j = i; j < studentCount - 1; j++) {
                students[j] = students[j + 1];
            }
            studentCount--;
            writeToCSV(); // Update CSV file
            printf("Student with Roll Number %d deleted successfully.\n", rollNumber);
            return;
        }
    }
    printf("Student with Roll Number %d not found.\n", rollNumber);
}

// Function to update a student's details
void updateStudent() {
    int rollNumber;
    printf("Enter Roll Number to update: ");
    scanf("%d", &rollNumber);

    for (int i = 0; i < studentCount; i++) {
        if (students[i].rollNumber == rollNumber) {
            getchar(); // Consume the leftover newline
            printf("Enter New First Name: ");
            fgets(students[i].firstName, sizeof(students[i].firstName), stdin);
            students[i].firstName[strcspn(students[i].firstName, "\n")] = '\0';
            printf("Enter New Course: ");
            fgets(students[i].course, sizeof(students[i].course), stdin);
            students[i].course[strcspn(students[i].course, "\n")] = '\0';

            writeToCSV(); // Update CSV file
            printf("Student details updated successfully.\n");
            return;
        }
    }
    printf("Student with Roll Number %d not found.\n", rollNumber);
}

// Function to count the total number of students
void countStudents() {
    printf("Total number of students: %d\n", studentCount);
}

// Function to print all student records
void printRecords() {
    if (studentCount == 0) {
        printf("No student records available.\n");
        return;
    }

    printf("\n--- Student Records ---\n");
    for (int i = 0; i < studentCount; i++) {
        printf("Roll Number: %d, Name: %s, Course: %s\n", students[i].rollNumber,
               students[i].firstName, students[i].course);
    }
    printf("-----------------------\n");
}
// Function to sort students by roll number or name
void sortStudents() {
    if (studentCount == 0) {
        printf("No student records available to sort.\n");
        return;
    }

    char choice[50];
    printf("Sort by (type either 'roll number' or 'first name'):\n");
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = '\0'; // Remove trailing newline
    strlwr(choice); // Convert to lowercase

    if (strcmp(choice, "roll number") == 0) {
        for (int i = 0; i < studentCount - 1; i++) {
            for (int j = i + 1; j < studentCount; j++) {
                if (students[i].rollNumber > students[j].rollNumber) {
                    Student temp = students[i];
                    students[i] = students[j];
                    students[j] = temp;
                }
            }
        }
        printf("Students sorted by Roll Number successfully!\n");
    } else if (strcmp(choice, "first name") == 0) {
        for (int i = 0; i < studentCount - 1; i++) {
            for (int j = i + 1; j < studentCount; j++) {
                if (strcmp(students[i].firstName, students[j].firstName) > 0) {
                    Student temp = students[i];
                    students[i] = students[j];
                    students[j] = temp;
                }
            }
        }
        printf("Students sorted by First Name successfully!\n");
    } else {
        printf("Invalid sorting option. Please type 'roll number' or 'first name'.\n");
    }
}


// Function to find a student by roll number
void findStudent() {
    int rollNumber;
    printf("Enter Roll Number to find: ");
    scanf("%d", &rollNumber);
    getchar(); // Consume newline

    for (int i = 0; i < studentCount; i++) {
        if (students[i].rollNumber == rollNumber) {
            printf("Student Found:\n");
            printf("Roll Number: %d, Name: %s, Course: %s\n", 
                   students[i].rollNumber, students[i].firstName, students[i].course);
            return;
        }
    }

    printf("Student with Roll Number %d not found.\n", rollNumber);
}

