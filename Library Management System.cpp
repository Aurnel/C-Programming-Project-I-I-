#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_USERS 100
#define MAX_BOOKS 1000

typedef struct {
    int id;
    char username[20];
    char password[20];
} User;

typedef struct {
    int book_id;
    char title[50];
    char author[50];
    char isbn[20];
    int is_borrowed; // 0: available, 1: borrowed
} Book;

User users[MAX_USERS];
Book books[MAX_BOOKS];
int user_count = 0;
int book_count = 0;
int dummy = 0;
int logged_in = -1; // Keeps track of the logged-in user (-1 if no one is logged in)

void saveData() {
    FILE *userFile = fopen("users.dat", "wb");
    if (userFile != NULL) {
        fwrite(users, sizeof(User), user_count, userFile);
        fclose(userFile);
    }

    FILE *bookFile = fopen("books.dat", "wb");
    if (bookFile != NULL) {
        fwrite(books, sizeof(Book), book_count, bookFile);
        fclose(bookFile);
    }
}

void loadData() {
    FILE *userFile = fopen("users.dat", "rb");
    if (userFile != NULL) {
        user_count = fread(users, sizeof(User), MAX_USERS, userFile);
        fclose(userFile);
    }

    FILE *bookFile = fopen("books.dat", "rb");
    if (bookFile != NULL) {
        book_count = fread(books, sizeof(Book), MAX_BOOKS, bookFile);
        fclose(bookFile);
    }
}

void logoutUser() {
    if (logged_in == -1) {
        printf("No user is currently logged in.\n");
    } else {
        printf("User %s has been logged out.\n", users[logged_in].username);
        logged_in = -1;
    }
}

void registerUser() {
    if (user_count >= MAX_USERS) {
        printf("User limit reached. Cannot register more users.\n");
        return;
    }

    char username[20];
    printf("Enter username: ");
    scanf(" %19s", username);

    // Check for duplicate username
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0) {
            printf("Username already exists. Please choose a different username.\n");
            return;
        }
    }

    strcpy(users[user_count].username, username);
    fflush(stdin);
    printf("Enter password: ");
    scanf(" %19s", users[user_count].password);
    users[user_count].id = user_count + 1;

    printf("User registered successfully! Your ID is %d\n", users[user_count].id);
    user_count++;
}

int loginUser() {
    char username[20], password[20];

    printf("Enter username: ");
    scanf(" %19s", username);
    fflush(stdin);
    printf("Enter password: ");
    scanf(" %19s", password);

    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0) {
            printf("Login successful! Welcome, %s.\n", username);
            logged_in = i;
            return 1;
        }
    }
    printf("Invalid username or password.\n");
    return 0;
}

void addBook() {
    if (book_count >= MAX_BOOKS) {
        printf("Book limit reached. Cannot add more books.\n");
        return;
    }

    char isbn[20];
    printf("Enter book ISBN: ");
    getchar(); // Clear buffer
    fgets(isbn, 20, stdin);
    isbn[strcspn(isbn, "\n")] = '\0'; // Remove newline

    // Check for duplicate ISBN
    for (int i = 0; i < book_count; i++) {
        if (strcmp(books[i].isbn, isbn) == 0) {
            printf("A book with this ISBN already exists.\n");
            return;
        }
    }

    strcpy(books[book_count].isbn, isbn);

    printf("Enter book title: ");
    fgets(books[book_count].title, 50, stdin);
    books[book_count].title[strcspn(books[book_count].title, "\n")] = '\0';

    printf("Enter book author: ");
    fgets(books[book_count].author, 50, stdin);
    books[book_count].author[strcspn(books[book_count].author, "\n")] = '\0';

    books[book_count].book_id = book_count + 1;
    books[book_count].is_borrowed = 0;

    printf("Book added successfully! Book ID is %d\n", books[book_count].book_id);
    book_count++;
}

void searchBooks() {
    char query[50];
    printf("Enter book title, author, or ISBN to search: ");
    getchar(); // Clear buffer
    fgets(query, 50, stdin);
    query[strcspn(query, "\n")] = '\0'; // Remove newline

    int found = 0;
    printf("\nSearch Results:\n");
    printf("------------------------------------------------------------\n");
    printf("ID   Title                          Author                 ISBN          Status\n");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < book_count; i++) {
        if (strstr(books[i].title, query) || strstr(books[i].author, query) || strstr(books[i].isbn, query)) {
            found = 1;
            printf("%-4d %-30s %-20s %-15s %s\n",
                   books[i].book_id,
                   books[i].title,
                   books[i].author,
                   books[i].isbn,
                   books[i].is_borrowed ? "Borrowed" : "Available");
        }
    }

    if (!found) {
        printf("No books found matching your query.\n");
    }
    printf("------------------------------------------------------------\n");
}

void borrowBook() {
    int book_id;
    printf("Enter the Book ID to borrow: ");
    scanf("%d", &book_id);

    if (book_id < 1 || book_id > book_count) {
        printf("Invalid Book ID.\n");
        return;
    }

    if (books[book_id - 1].is_borrowed) {
        printf("Sorry, this book is already borrowed.\n");
    } else {
        books[book_id - 1].is_borrowed = 1;
        printf("You have successfully borrowed the book: %s\n", books[book_id - 1].title);
    }
}

void returnBook() {
    int book_id;
    printf("Enter the Book ID to return: ");
    scanf("%d", &book_id);

    if (book_id < 1 || book_id > book_count) {
        printf("Invalid Book ID.\n");
        return;
    }

    if (!books[book_id - 1].is_borrowed) {
        printf("This book was not borrowed.\n");
    } else {
        books[book_id - 1].is_borrowed = 0;
        printf("You have successfully returned the book: %s\n", books[book_id - 1].title);
    }
}

void saveDataAndExit() {
    saveData();
    printf("Data saved. Exiting the program. Goodbye!\n");
    exit(0);
}

void menu() {
    printf("\nLibrary Management System\n");
    printf("1. Register\n");  // New option
    printf("2. Login\n");
    printf("3. Logout\n");
    printf("4. Add Books\n");
    printf("5. Search Books\n");
    printf("6. Borrow Book\n");
    printf("7. Return Book\n");
    printf("8. Exit\n");
}

int main() {
    loadData();
    int choice;

    while (1) {
        if(dummy == 0)
        {
        	menu();
		}
		dummy ++;
		printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerUser();  // Call the registration function
                break;
            case 2:
                if (logged_in == -1) {
                    loginUser();
                } else {
                    printf("You are already logged in as %s.\n", users[logged_in].username);
                }
                break;
            case 3:
                logoutUser();
                break;
            case 4:
                if (logged_in != -1) {
                    addBook();
                } else {
                    printf("You must be logged in to add books.\n");
                }
                break;
            case 5:
                searchBooks();
                break;
            case 6:
                if (logged_in != -1) {
                    borrowBook();
                } else {
                    printf("You must be logged in to borrow books.\n");
                }
                break;
            case 7:
                if (logged_in != -1) {
                    returnBook();
                } else {
                    printf("You must be logged in to return books.\n");
                }
                break;
            case 8:
                saveDataAndExit();
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}


