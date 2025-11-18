#include <stdio.h>
#include <string.h>

struct Library {
    int book_id;
    char book_name[50];
    char author[50];
    char customer_name[50];
    char issue_date[20];
    char due_date[20];
    int isIssued;
};

struct Library books[100];
int count = 0;

void addBook() {
    printf("\nEnter Book ID: ");
    scanf("%d", &books[count].book_id);
    printf("Enter Book Name: ");
    scanf(" %[^\n]", books[count].book_name);
    printf("Enter Author Name: ");
    scanf(" %[^\n]", books[count].author);
    books[count].isIssued = 0;
    count++;
    printf("\nBook added successfully!\n");
}

void displayBooks() {
    if(count == 0) {
        printf("\nNo books available.\n");
        return;
    }
    printf("\n--- Library Books ---\n");
    for(int i = 0; i < count; i++) {
        printf("\nBook ID: %d", books[i].book_id);
        printf("\nBook Name: %s", books[i].book_name);
        printf("\nAuthor: %s", books[i].author);
        if(books[i].isIssued)
            printf("\nIssued to: %s\nIssue Date: %s\nDue Date: %s", books[i].customer_name, books[i].issue_date, books[i].due_date);
        else
            printf("\nStatus: Available");
        printf("\n----------------------");
    }
}

void issueBook() {
    int id, found = 0;
    printf("\nEnter Book ID to issue: ");
    scanf("%d", &id);
    for(int i = 0; i < count; i++) {
        if(books[i].book_id == id && books[i].isIssued == 0) {
            printf("Enter Customer Name: ");
            scanf(" %[^\n]", books[i].customer_name);
            printf("Enter Issue Date (dd/mm/yyyy): ");
            scanf(" %[^\n]", books[i].issue_date);
            printf("Enter Due Date (dd/mm/yyyy): ");
            scanf(" %[^\n]", books[i].due_date);
            books[i].isIssued = 1;
            printf("\nBook issued successfully!\n");
            found = 1;
            break;
        }
    }
    if(!found)
        printf("\nBook not available or invalid ID.\n");
}

void returnBook() {
    int id, found = 0;
    printf("\nEnter Book ID to return: ");
    scanf("%d", &id);
    for(int i = 0; i < count; i++) {
        if(books[i].book_id == id && books[i].isIssued == 1) {
            books[i].isIssued = 0;
            printf("\nBook returned successfully!\n");
            found = 1;
            break;
        }
    }
    if(!found)
        printf("\nInvalid Book ID or Book was not issued.\n");
}

int main() {
    int choice = 0;

    printf("=== Simple Library Management System ===\n");

    do {
        printf("\n\n1. Add Book");
        printf("\n2. Display Books");
        printf("\n3. Issue Book");
        printf("\n4. Return Book");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            // clear invalid input
            while(getchar() != '\n');
            printf("\nInvalid input! Please enter a number.\n");
            continue;
        }

        switch(choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: issueBook(); break;
            case 4: returnBook(); break;
            case 5: printf("\nThank you! Exiting...\n"); break;
            default: printf("\nInvalid choice! Try again.\n");
        }
    } while(choice != 5);

    return 0;
}
