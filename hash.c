#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 13

struct Book {
    int isbn;
    char title[50], genre[30];
    struct Book *next;
};

struct Book *table[TABLE_SIZE] = {NULL};
int collisions = 0;

// Add book
void addBook() {
    int isbn, index;
    struct Book *temp, *newnode;

    printf("Enter ISBN: ");
    scanf("%d", &isbn);

    index = isbn % TABLE_SIZE;
    temp = table[index];

    while (temp != NULL) {
        if (temp->isbn == isbn) {
            printf("Duplicate ISBN! Book already exists.\n");
            return;
        }
        temp = temp->next;
    }

    newnode = (struct Book*)malloc(sizeof(struct Book));

    newnode->isbn = isbn;

    printf("Enter title: ");
    scanf(" %[^\n]", newnode->title);

    printf("Enter genre: ");
    scanf(" %[^\n]", newnode->genre);

    if (table[index] != NULL)
        collisions++;

    newnode->next = table[index];
    table[index] = newnode;

    printf("Book added successfully!\n");
}

// Search book
void getBook() {
    int isbn, index;
    struct Book *temp;

    printf("Enter ISBN to search: ");
    scanf("%d", &isbn);

    index = isbn % TABLE_SIZE;
    temp = table[index];

    while (temp != NULL) {
        if (temp->isbn == isbn) {
            printf("Title: %s\n", temp->title);
            printf("Genre: %s\n", temp->genre);
            return;
        }
        temp = temp->next;
    }

    printf("Book not found!\n");
}

// Display collision count
void getCollisionCount() {
    printf("Total collisions: %d\n", collisions);
}

// Main function
int main() {
    int choice;

    while (1) {
        printf("\n--- LIBRARY BOOK CATALOG ---\n");
        printf("1. Add Book\n");
        printf("2. Search Book\n");
        printf("3. Collision Count\n");
        printf("4. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addBook(); break;
            case 2: getBook(); break;
            case 3: getCollisionCount(); break;
            case 4: exit(0);
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}