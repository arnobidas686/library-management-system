#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STR 100
#define FINE_PER_DAY 5
#define ALLOWED_DAYS 14
#define DATA_FILE "library_records.dat"

typedef struct Book {
    int bookID;
    char title[MAX_STR];
    char author[MAX_STR];
    int isIssued;
    char issuedTo[MAX_STR];
    struct Book *next;
} Book;

typedef struct Transaction {
    char log[180];
    struct Transaction *next;
} Transaction;

typedef struct {
    int bookID;
    char title[MAX_STR];
    char author[MAX_STR];
    int isIssued;
    char issuedTo[MAX_STR];
} BookRecord;

Book *head = NULL;
Transaction *top = NULL;

/* Input helper */
void readLine(char *str, int size) {
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0';
}

/* Case-insensitive comparison */
int compareIgnoreCase(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) !=
            tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

/* Linked Stack */
void pushTransaction(const char *message) {
    Transaction *newNode =
        (Transaction *)malloc(sizeof(Transaction));

    if (newNode == NULL)
        return;

    snprintf(newNode->log, sizeof(newNode->log),
             "%s", message);

    newNode->next = top;
    top = newNode;
}

void viewTransactions() {
    Transaction *temp = top;

    printf("\n--- Recent Transactions ---\n");

    if (temp == NULL) {
        printf("No transactions available.\n");
        return;
    }

    while (temp != NULL) {
        printf("%s\n", temp->log);
        temp = temp->next;
    }
}

/* Save records to binary file */
void saveRecordsToFile() {
    FILE *fp = fopen(DATA_FILE, "wb");

    if (fp == NULL) {
        printf("Unable to save records.\n");
        return;
    }

    Book *temp = head;

    while (temp != NULL) {
        BookRecord record;

        record.bookID = temp->bookID;
        strcpy(record.title, temp->title);
        strcpy(record.author, temp->author);
        record.isIssued = temp->isIssued;
        strcpy(record.issuedTo, temp->issuedTo);

        fwrite(&record, sizeof(BookRecord), 1, fp);
        temp = temp->next;
    }

    fclose(fp);
}

/* Load records from binary file */
void loadRecordsFromFile() {
    FILE *fp = fopen(DATA_FILE, "rb");

    if (fp == NULL)
        return;

    BookRecord record;

    while (fread(&record, sizeof(BookRecord), 1, fp) == 1) {
        Book *newNode = (Book *)malloc(sizeof(Book));

        if (newNode == NULL)
            break;

        newNode->bookID = record.bookID;
        strcpy(newNode->title, record.title);
        strcpy(newNode->author, record.author);
        newNode->isIssued = record.isIssued;
        strcpy(newNode->issuedTo, record.issuedTo);

        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
        } else {
            Book *temp = head;

            while (temp->next != NULL)
                temp = temp->next;

            temp->next = newNode;
        }
    }

    fclose(fp);
}

/* Search book by ID */
Book *findBook(int id) {
    Book *temp = head;

    while (temp != NULL) {
        if (temp->bookID == id)
            return temp;

        temp = temp->next;
    }

    return NULL;
}

/* Add new book */
void addBook() {
    Book *newNode = (Book *)malloc(sizeof(Book));

    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    printf("Enter Book ID: ");
    scanf("%d", &newNode->bookID);
    getchar();

    if (findBook(newNode->bookID) != NULL) {
        printf("Duplicate Book ID! Book not added.\n");
        free(newNode);
        return;
    }

    printf("Enter Book Title: ");
    readLine(newNode->title, MAX_STR);

    printf("Enter Author Name: ");
    readLine(newNode->author, MAX_STR);

    newNode->isIssued = 0;
    strcpy(newNode->issuedTo, "None");
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        Book *temp = head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    saveRecordsToFile();
    pushTransaction("A new book was added.");

    printf("Book added successfully!\n");
}

/* Display all books */
void displayBooks() {
    Book *temp = head;

    printf("\nID\tTitle\t\tAuthor\t\tStatus\t\tIssued To\n");
    printf("-------------------------------------------------------------\n");

    if (temp == NULL) {
        printf("No books available.\n");
        return;
    }

    while (temp != NULL) {
        printf("%d\t%s\t%s\t%s\t%s\n",
               temp->bookID,
               temp->title,
               temp->author,
               temp->isIssued ? "Issued" : "Available",
               temp->issuedTo);

        temp = temp->next;
    }
}

/* Search book */
void searchBook() {
    int choice, id;
    char title[MAX_STR];
    Book *temp;

    printf("\n1. Search by Book ID\n");
    printf("2. Search by Title\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    getchar();

    if (choice == 1) {
        printf("Enter Book ID: ");
        scanf("%d", &id);
        temp = findBook(id);
    } else if (choice == 2) {
        printf("Enter Book Title: ");
        readLine(title, MAX_STR);

        temp = head;

        while (temp != NULL &&
               !compareIgnoreCase(temp->title, title)) {
            temp = temp->next;
        }
    } else {
        printf("Invalid choice.\n");
        return;
    }

    if (temp == NULL) {
        printf("Book not found.\n");
    } else {
        printf("\nBook ID: %d\n", temp->bookID);
        printf("Title: %s\n", temp->title);
        printf("Author: %s\n", temp->author);
        printf("Status: %s\n",
               temp->isIssued ? "Issued" : "Available");
        printf("Issued To: %s\n", temp->issuedTo);
    }
}

/* Issue book */
void issueBook() {
    int id;
    char studentName[MAX_STR];
    char logMsg[180];

    printf("Enter Book ID to issue: ");
    scanf("%d", &id);
    getchar();

    Book *temp = findBook(id);

    if (temp == NULL) {
        printf("Book ID not found.\n");
        return;
    }

    if (temp->isIssued) {
        printf("Book is already issued to %s.\n",
               temp->issuedTo);
        return;
    }

    printf("Enter Student Name: ");
    readLine(studentName, MAX_STR);

    strcpy(temp->issuedTo, studentName);
    temp->isIssued = 1;

    saveRecordsToFile();

    snprintf(logMsg, sizeof(logMsg),
             "ISSUED: Book ID %d to %s",
             id, studentName);

    pushTransaction(logMsg);

    printf("Book issued successfully!\n");
}

/* Return book and calculate fine */
void returnBook() {
    int id, daysKept, fine;
    char logMsg[180];

    printf("Enter Book ID to return: ");
    scanf("%d", &id);

    Book *temp = findBook(id);

    if (temp == NULL) {
        printf("Book ID not found.\n");
        return;
    }

    if (!temp->isIssued) {
        printf("This book is not currently issued.\n");
        return;
    }

    printf("Enter total number of days kept: ");
    scanf("%d", &daysKept);

    if (daysKept < 0) {
        printf("Invalid number of days.\n");
        return;
    }

    if (daysKept > ALLOWED_DAYS) {
        fine = (daysKept - ALLOWED_DAYS) * FINE_PER_DAY;
        printf("Late Return! Fine: Rs. %d\n", fine);
    } else {
        fine = 0;
        printf("Returned on time. No fine.\n");
    }

    temp->isIssued = 0;
    strcpy(temp->issuedTo, "None");

    saveRecordsToFile();

    snprintf(logMsg, sizeof(logMsg),
             "RETURNED: Book ID %d. Fine: Rs. %d",
             id, fine);

    pushTransaction(logMsg);

    printf("Book returned successfully!\n");
}

/* Remove book */
void removeBook() {
    int id;

    printf("Enter Book ID to remove: ");
    scanf("%d", &id);

    Book *temp = head;
    Book *prev = NULL;

    while (temp != NULL && temp->bookID != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Book not found.\n");
        return;
    }

    if (temp->isIssued) {
        printf("Cannot remove an issued book.\n");
        return;
    }

    if (prev == NULL) {
        head = temp->next;
    } else {
        prev->next = temp->next;
    }

    free(temp);

    saveRecordsToFile();
    pushTransaction("A book record was removed.");

    printf("Book removed successfully!\n");
}

/* Free allocated memory */
void freeMemory() {
    Book *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }

    Transaction *t;

    while (top != NULL) {
        t = top;
        top = top->next;
        free(t);
    }
}

/* Main function */
int main() {
    int choice;

    loadRecordsFromFile();

    do {
        printf("\n====================================\n");
        printf("     LIBRARY MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Add New Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book\n");
        printf("4. Issue Book to Student\n");
        printf("5. Return Book & Calculate Fine\n");
        printf("6. Remove Book Record\n");
        printf("7. View Recent Transactions\n");
        printf("8. Exit\n");

        printf("------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                searchBook();
                break;

            case 4:
                issueBook();
                break;

            case 5:
                returnBook();
                break;

            case 6:
                removeBook();
                break;

            case 7:
                viewTransactions();
                break;

            case 8:
                saveRecordsToFile();
                freeMemory();
                printf("Thank you for using the system!\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 8);

    return 0;
}
