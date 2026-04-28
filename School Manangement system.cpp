#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 150
#define MAX_NAME_LENGTH 50
#define MAX_ADDR_LENGTH 100
#define CSV_FILE "students.csv"

// Nested structure for School Grade/Class
typedef struct GradeInfo {
    int level;
    char section;
} GradeInfo;

typedef struct Student {
    int rollNumber;
    char firstName[MAX_NAME_LENGTH];
    char middleName[MAX_NAME_LENGTH];
    char lastName[MAX_NAME_LENGTH];
    GradeInfo grade; // Nested structure
    char course[MAX_NAME_LENGTH];
    char permResidence[MAX_ADDR_LENGTH];
    char tempResidence[MAX_ADDR_LENGTH];
    char contact[20];
} Student;

Student students[MAX_STUDENTS];
int studentCount = 0;
int dummy = 0;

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

int main() {
    readFromCSV(); 
    char command[50];
    int choice = 0;
    if(dummy == 0) {
        showMenu();
    }
    dummy++;

    do {
        printf("\nEnter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0';
        strlwr(command);

        if (strcmp(command, "add") == 0) choice = 1;
        else if (strcmp(command, "delete") == 0) choice = 2;
        else if (strcmp(command, "update") == 0) choice = 3;
        else if (strcmp(command, "count") == 0) choice = 4;
        else if (strcmp(command, "print file") == 0) choice = 5;
        else if (strcmp(command, "sort") == 0) choice = 6;
        else if (strcmp(command, "find") == 0) choice = 7;
        else if (strcmp(command, "exit file") == 0) choice = 8;
        else if (strcmp(command, "help") == 0) choice = 9;
        else {
            printf("Invalid command. Please try again.\n");
            continue;
        }

        handleChoice(choice);
    } while (choice != 8);

    return 0;
}

void showMenu() {
    printf("\n--- School Management System ---\n");
    printf("Available commands:\n");
    printf("1. Add - Add a new student\n");
    printf("2. Delete - Delete a student by roll number\n");
    printf("3. Update - Update student details\n");
    printf("4. Count - Display total students\n");
    printf("5. Print file - Display all student records\n");
    printf("6. Sort - Sort student records\n");
    printf("7. Find - Find a student by roll number\n");
    printf("8. Exit file - Exit the program\n");
    printf("9. Help - Display Commands\n");
    printf("---------------------------------\n");
}

void handleChoice(int choice) {
    switch (choice) {
        case 1: addStudent(); break;
        case 2: deleteStudent(); break;
        case 3: updateStudent(); break;
        case 4: countStudents(); break;
        case 5: printRecords(); break;
        case 6: sortStudents(); break;
        case 7: findStudent(); break;
        case 8: printf("Exiting program. Goodbye!\n"); break;
        case 9: showMenu(); break;
        default: printf("Invalid choice.\n");
    }
}

void writeToCSV() {
    FILE *file = fopen(CSV_FILE, "w");
    if (!file) {
        printf("Error: Could not open file for writing.\n");
        return;
    }
    for (int i = 0; i < studentCount; i++) {
        fprintf(file, "%d,%s,%s,%s,%d,%c,%s,%s,%s,%s\n", 
                students[i].rollNumber, students[i].firstName, students[i].middleName, 
                students[i].lastName, students[i].grade.level, students[i].grade.section,
                students[i].course, students[i].permResidence, 
                students[i].tempResidence, students[i].contact);
    }
    fclose(file);
}

void readFromCSV() {
    FILE *file = fopen(CSV_FILE, "r");
    if (!file) {
        printf("No previous records found. Starting fresh.\n");
        return;
    }

    char line[700];
    while (fgets(line, sizeof(line), file) && studentCount < MAX_STUDENTS) {
        sscanf(line, "%d,%49[^,],%49[^,],%49[^,],%d,%c,%49[^,],%99[^,],%99[^,],%19[^\n]", 
               &students[studentCount].rollNumber,
               students[studentCount].firstName, students[studentCount].middleName,
               students[studentCount].lastName, 
               &students[studentCount].grade.level, &students[studentCount].grade.section,
               students[studentCount].course,
               students[studentCount].permResidence, students[studentCount].tempResidence,
               students[studentCount].contact);
        studentCount++;
    }
    fclose(file);
}

void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        printf("Error: Maximum capacity reached.\n");
        return;
    }

    int newRoll, newGrade;
    char newSection;

    // 1. Get the "Unique Keys" first
    printf("Enter Grade Level (e.g., 10): ");
    scanf("%d", &newGrade);
    getchar(); 
    printf("Enter Section (e.g., A): ");
    scanf("%c", &newSection);
    getchar();
    printf("Enter Roll Number: ");
    scanf("%d", &newRoll);
    getchar();

    // 2. Validation Check: Does this specific Roll/Grade/Section combo exist?
    for (int i = 0; i < studentCount; i++) {
        if (students[i].grade.level == newGrade && 
            students[i].grade.section == newSection && 
            students[i].rollNumber == newRoll) {
            
            printf("\n[Error] Student with the roll no %d in Grade %d-%c already exists!\n", 
                   newRoll, newGrade, newSection);
            return; // Returns to "Enter command:" loop in main()
        }
    }

    // 3. If we passed the check, continue adding the rest of the data
    students[studentCount].grade.level = newGrade;
    students[studentCount].grade.section = newSection;
    students[studentCount].rollNumber = newRoll;

    printf("Enter First Name: ");
    fgets(students[studentCount].firstName, MAX_NAME_LENGTH, stdin);
    students[studentCount].firstName[strcspn(students[studentCount].firstName, "\n")] = 0;

    printf("Enter Middle Name: ");
    fgets(students[studentCount].middleName, MAX_NAME_LENGTH, stdin);
    students[studentCount].middleName[strcspn(students[studentCount].middleName, "\n")] = 0;

    printf("Enter Last Name: ");
    fgets(students[studentCount].lastName, MAX_NAME_LENGTH, stdin);
    students[studentCount].lastName[strcspn(students[studentCount].lastName, "\n")] = 0;

    printf("Enter Course: ");
    fgets(students[studentCount].course, MAX_NAME_LENGTH, stdin);
    students[studentCount].course[strcspn(students[studentCount].course, "\n")] = 0;

    printf("Enter Permanent Residence: ");
    fgets(students[studentCount].permResidence, MAX_ADDR_LENGTH, stdin);
    students[studentCount].permResidence[strcspn(students[studentCount].permResidence, "\n")] = 0;

    printf("Enter Temporary Residence: ");
    fgets(students[studentCount].tempResidence, MAX_ADDR_LENGTH, stdin);
    students[studentCount].tempResidence[strcspn(students[studentCount].tempResidence, "\n")] = 0;

    printf("Enter Contact: ");
    fgets(students[studentCount].contact, 20, stdin);
    students[studentCount].contact[strcspn(students[studentCount].contact, "\n")] = 0;

    studentCount++;
    writeToCSV();
    printf("Student added successfully!\n");
}

void deleteStudent() {
    int tGrade, tRoll;
    char tSection;
    printf("\n--- Delete Student ---\n");
    printf("Enter Grade Level: "); scanf("%d", &tGrade);
    getchar();
    printf("Enter Section: "); scanf("%c", &tSection);
    getchar();
    printf("Enter Roll Number: "); scanf("%d", &tRoll);
    getchar();

    for (int i = 0; i < studentCount; i++) {
        if (students[i].grade.level == tGrade && 
            students[i].grade.section == tSection && 
            students[i].rollNumber == tRoll) {
            
            for (int j = i; j < studentCount - 1; j++) {
                students[j] = students[j + 1];
            }
            studentCount--;
            writeToCSV();
            printf("Student record deleted successfully.\n");
            return;
        }
    }
    printf("No matching student found to delete.\n");
}

void updateStudent() {
    if (studentCount == 0) {
        printf("No records available to update.\n");
        return;
    }

    int targetGrade, targetRoll;
    char targetSection;
    char buffer[MAX_ADDR_LENGTH];

    printf("\n--- Update Student Record ---\n");
    printf("Enter Grade Level of student: ");
    scanf("%d", &targetGrade);
    getchar();
    printf("Enter Section: ");
    scanf("%c", &targetSection);
    getchar();
    printf("Enter Roll Number: ");
    scanf("%d", &targetRoll);
    getchar();

    for (int i = 0; i < studentCount; i++) {
        if (students[i].grade.level == targetGrade && 
            students[i].grade.section == targetSection && 
            students[i].rollNumber == targetRoll) {
            
            printf("\nStudent Found! (Press ENTER to keep current value)\n");

            // Update Course
            printf("Current Course [%s]: ", students[i].course);
            fgets(buffer, sizeof(buffer), stdin);
            if (buffer[0] != '\n') {
                buffer[strcspn(buffer, "\n")] = 0;
                strcpy(students[i].course, buffer);
            }

            // Update Contact
            printf("Current Contact [%s]: ", students[i].contact);
            fgets(buffer, sizeof(buffer), stdin);
            if (buffer[0] != '\n') {
                buffer[strcspn(buffer, "\n")] = 0;
                strcpy(students[i].contact, buffer);
            }

            // Update Temporary Residence
            printf("Current Temp Residence [%s]: ", students[i].tempResidence);
            fgets(buffer, sizeof(buffer), stdin);
            if (buffer[0] != '\n') {
                buffer[strcspn(buffer, "\n")] = 0;
                strcpy(students[i].tempResidence, buffer);
            }

            // Note: We usually don't update Roll No/Grade/Section here 
            // as they are the "keys" to find the student.

            writeToCSV();
            printf("\nUpdate successful!\n");
            return;
        }
    }
    printf("\nStudent not found.\n");
}

void countStudents() {
    printf("Total Students: %d\n", studentCount);
}

void printRecords() {
    if (studentCount == 0) {
        printf("No records to display.\n");
        return;
    }

    char choice1[20], choice2[20];
    printf("Display 'all' or 'specific' grade? ");
    fgets(choice1, sizeof(choice1), stdin);
    choice1[strcspn(choice1, "\n")] = 0;
    strlwr(choice1);

    if (strcmp(choice1, "all") == 0) {
        // Standard "Print All" logic
        printf("\n--- All Student Records ---\n");
        for (int i = 0; i < studentCount; i++) {
            printf("Roll: %d | Grade: %d-%c | Name: %s %s %s\n", 
                   students[i].rollNumber, students[i].grade.level, students[i].grade.section,
                   students[i].firstName, students[i].middleName, students[i].lastName);
        }
    } 
    else if (strcmp(choice1, "specific") == 0) {
        int targetGrade;
        printf("Enter Grade Level: ");
        scanf("%d", &targetGrade);
        getchar(); // Clean buffer

        printf("Display 'all' sections or 'specific' section in Grade %d? ", targetGrade);
        fgets(choice2, sizeof(choice2), stdin);
        choice2[strcspn(choice2, "\n")] = 0;
        strlwr(choice2);

        if (strcmp(choice2, "all") == 0) {
            printf("\n--- All Students in Grade %d ---\n", targetGrade);
            int found = 0;
            for (int i = 0; i < studentCount; i++) {
                if (students[i].grade.level == targetGrade) {
                    printf("Roll: %d | Section: %c | Name: %s %s %s\n", 
                           students[i].rollNumber, students[i].grade.section,
                           students[i].firstName, students[i].middleName, students[i].lastName);
                    found = 1;
                }
            }
            if (!found) printf("No students found in Grade %d.\n", targetGrade);
        } 
        else if (strcmp(choice2, "specific") == 0) {
            char targetSection;
            printf("Enter Section (e.g., A): ");
            scanf("%c", &targetSection);
            getchar();

            printf("\n--- Students in Grade %d-%c ---\n", targetGrade, targetSection);
            int found = 0;
            for (int i = 0; i < studentCount; i++) {
                if (students[i].grade.level == targetGrade && students[i].grade.section == targetSection) {
                    printf("Roll: %d | Name: %s %s %s | Contact: %s\n", 
                           students[i].rollNumber, students[i].firstName, 
                           students[i].middleName, students[i].lastName, students[i].contact);
                    found = 1;
                }
            }
            if (!found) printf("No students found in Grade %d-%c.\n", targetGrade, targetSection);
        }
    }
}

void sortStudents() {
    if (studentCount == 0) {
        printf("No records available.\n");
        return;
    }

    char choice[50];
    printf("Sort options: 'global roll', 'first name', 'class', or 'specific class': ");
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = '\0';
    strlwr(choice);

    // --- NEW: SPECIFIC CLASS SORT ---
    if (strcmp(choice, "specific class") == 0) {
        int targetGrade;
        char targetSection;
        printf("Enter Grade Level to sort: ");
        scanf("%d", &targetGrade);
        getchar();
        printf("Enter Section: ");
        scanf("%c", &targetSection);
        getchar();

        // Create a temporary array of pointers to the matching students
        Student *tempList[MAX_STUDENTS];
        int foundCount = 0;

        for (int i = 0; i < studentCount; i++) {
            if (students[i].grade.level == targetGrade && students[i].grade.section == targetSection) {
                tempList[foundCount] = &students[i];
                foundCount++;
            }
        }

        if (foundCount == 0) {
            printf("No students found in Grade %d-%c.\n", targetGrade, targetSection);
            return;
        }

        // Sort only the found students by Roll Number
        for (int i = 0; i < foundCount - 1; i++) {
            for (int j = 0; j < foundCount - i - 1; j++) {
                if (tempList[j]->rollNumber > tempList[j+1]->rollNumber) {
                    Student *temp = tempList[j];
                    tempList[j] = tempList[j+1];
                    tempList[j+1] = temp;
                }
            }
        }

        // Display the sorted class list
        printf("\n--- Sorted List for Grade %d-%c ---\n", targetGrade, targetSection);
        for (int i = 0; i < foundCount; i++) {
            printf("Roll: %d | Name: %s %s %s\n", 
                   tempList[i]->rollNumber, tempList[i]->firstName, 
                   tempList[i]->middleName, tempList[i]->lastName);
        }
        return; // Exit sort function after specific display
    }

    // --- Existing Global Sorting Logic ---
    for (int i = 0; i < studentCount - 1; i++) {
        for (int j = 0; j < studentCount - i - 1; j++) {
            int swapNeeded = 0;
            if (strcmp(choice, "global roll") == 0) {
                if (students[j].rollNumber > students[j+1].rollNumber) swapNeeded = 1;
            } 
            else if (strcmp(choice, "first name") == 0) {
                if (strcmp(students[j].firstName, students[j+1].firstName) > 0) swapNeeded = 1;
            }
            else if (strcmp(choice, "class") == 0) {
                if (students[j].grade.level > students[j+1].grade.level) swapNeeded = 1;
                else if (students[j].grade.level == students[j+1].grade.level && 
                         students[j].grade.section > students[j+1].grade.section) swapNeeded = 1;
            }

            if (swapNeeded) {
                Student temp = students[j];
                students[j] = students[j+1];
                students[j+1] = temp;
            }
        }
    }
    printf("Global sort complete.\n");
}
void findStudent() {
    if (studentCount == 0) {
        printf("No records available to search.\n");
        return;
    }

    int targetGrade, targetRoll;
    char targetSection;

    printf("\n--- Search Student ---\n");
    printf("Enter Grade Level: ");
    scanf("%d", &targetGrade);
    getchar(); // Clean buffer

    printf("Enter Section: ");
    scanf("%c", &targetSection);
    getchar(); // Clean buffer

    printf("Enter Roll Number: ");
    scanf("%d", &targetRoll);
    getchar(); // Clean buffer

    for (int i = 0; i < studentCount; i++) {
        // Checking all three conditions for a perfect match
        if (students[i].grade.level == targetGrade && 
            students[i].grade.section == targetSection && 
            students[i].rollNumber == targetRoll) {
            
            printf("\n--- Student Found ---\n");
            printf("Name:    %s %s %s\n", students[i].firstName, students[i].middleName, students[i].lastName);
            printf("Class:   Grade %d, Section %c\n", students[i].grade.level, students[i].grade.section);
            printf("Roll No: %d\n", students[i].rollNumber);
            printf("Course:  %s\n", students[i].course);
            printf("Contact: %s\n", students[i].contact);
            printf("Perm:    %s\n", students[i].permResidence);
            printf("Temp:    %s\n", students[i].tempResidence);
            printf("----------------------\n");
            return;
        }
    }

    printf("\n[Error] Student with Roll %d in Grade %d-%c not found.\n", targetRoll, targetGrade, targetSection);
}
