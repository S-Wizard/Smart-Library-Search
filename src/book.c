#include <stdio.h>
#include <string.h>
#include "../include/book.h"
#include "../include/trie.h"
#define DATA_FILE "../data/books.txt"
#define RECENT_FILE "../data/recent.txt"


/* Global book storage */
Book books[MAX_BOOKS];
int bookCount = 0;

/* Recently accessed queue */
static int recentQueue[RECENT_SIZE];
static int recentCount = 0;

/* External Trie root (created in main.c) */
extern TrieNode* root;

/* Add a new book */
void addBook() {
    if (bookCount >= MAX_BOOKS) {
        printf("Library storage is full.\n");
        return;
    }

    Book newBook;

    printf("Enter Book ID: ");
    scanf("%d", &newBook.id);
    getchar();  // clear newline

    printf("Enter Book Title: ");
    fgets(newBook.title, MAX_TITLE_LEN, stdin);
    newBook.title[strcspn(newBook.title, "\n")] = '\0';

    /* Check for duplicate title */
    if (searchExactTitle(root, newBook.title) != -1) {
        printf("Book with this title already exists.\n");
        return;
    }

    printf("Enter Author Name: ");
    fgets(newBook.author, MAX_AUTHOR_LEN, stdin);
    newBook.author[strcspn(newBook.author, "\n")] = '\0';

    printf("Enter Category: ");
    fgets(newBook.category, MAX_CATEGORY_LEN, stdin);
    newBook.category[strcspn(newBook.category, "\n")] = '\0';

    printf("Enter Number of Copies: ");
    scanf("%d", &newBook.copies);

    newBook.borrowCount = 0;

    /* Store book */
    books[bookCount] = newBook;

    /* Insert title into Trie */
    insertTitle(root, newBook.title, bookCount);

    bookCount++;
    saveBooksToFile();

    printf("Book added successfully.\n");
}

/* Display details of a single book */
void displayBook(int index) {
    if (index < 0 || index >= bookCount) {
        printf("Invalid book record.\n");
        return;
    }

    printf("\n--- Book Details ---\n");
    printf("ID       : %d\n", books[index].id);
    printf("Title    : %s\n", books[index].title);
    printf("Author   : %s\n", books[index].author);
    printf("Category : %s\n", books[index].category);
    printf("Copies   : %d\n", books[index].copies);
    printf("Borrowed : %d times\n", books[index].borrowCount);
}

/* Borrow a book */
void borrowBook() {
    char title[MAX_TITLE_LEN];
    getchar();  // clear newline

    printf("Enter book title to borrow: ");
    fgets(title, MAX_TITLE_LEN, stdin);
    title[strcspn(title, "\n")] = '\0';

    int index = searchExactTitle(root, title);

    if (index == -1) {
        printf("Book not found.\n");
        return;
    }

    if (books[index].copies > 0) {
        books[index].copies--;
        books[index].borrowCount++;
        printf("Book borrowed successfully.\n");
        saveBooksToFile();
        addToRecent(index);
    }
    else {
        printf("No copies available.\n");
    }
}

/* Return a book */
void returnBook() {
    char title[MAX_TITLE_LEN];
    getchar();  // clear newline

    printf("Enter book title to return: ");
    fgets(title, MAX_TITLE_LEN, stdin);
    title[strcspn(title, "\n")] = '\0';

    int index = searchExactTitle(root, title);

    if (index == -1) {
        printf("Book not found.\n");
        return;
    }

    books[index].copies++;
    saveBooksToFile();

    printf("Book returned successfully.\n");
    addToRecent(index);
}

void loadRecentFromFile() {
    FILE* file = fopen(RECENT_FILE, "r");
    if (file == NULL) {
        return;
    }

    recentCount = 0;

    while (recentCount < RECENT_SIZE &&
           fscanf(file, "%d", &recentQueue[recentCount]) == 1) {
        recentCount++;
    }

    fclose(file);
}

void saveRecentToFile() {
    FILE* file = fopen(RECENT_FILE, "w");
    if (file == NULL) {
        return;
    }

    for (int i = 0; i < recentCount; i++) {
        fprintf(file, "%d\n", recentQueue[i]);
    }

    fclose(file);
}

/* Load books from file */
void loadBooksFromFile() {
    FILE* file = fopen(DATA_FILE, "r");
    if (file == NULL) {
        return; // file may not exist initially
    }

    Book temp;
    char line[512];

    while (fgets(line, sizeof(line), file)) {
        sscanf(
            line,
            "%d|%[^|]|%[^|]|%[^|]|%d|%d",
            &temp.id,
            temp.title,
            temp.author,
            temp.category,
            &temp.copies,
            &temp.borrowCount
        );


        books[bookCount] = temp;
        insertTitle(root, temp.title, bookCount);
        bookCount++;
    }

    fclose(file);
}

/* Save books to file */
void saveBooksToFile() {
    FILE* file = fopen(DATA_FILE, "w");
    if (file == NULL) {
        printf("Failed to save data.\n");
        return;
    }

    for (int i = 0; i < bookCount; i++) {
        fprintf(
            file,
            "%d|%s|%s|%s|%d|%d\n",
            books[i].id,
            books[i].title,
            books[i].author,
            books[i].category,
            books[i].copies,
            books[i].borrowCount
        );
    }

    fclose(file);
}

/* Add book to recently accessed queue */
void addToRecent(int bookIndex) {
    // Remove if already exists
    for (int i = 0; i < recentCount; i++) {
        if (recentQueue[i] == bookIndex) {
            for (int j = i; j < recentCount - 1; j++) {
                recentQueue[j] = recentQueue[j + 1];
            }
            recentCount--;
            break;
        }
    }

    // If full, remove oldest
    if (recentCount == RECENT_SIZE) {
        for (int i = 1; i < RECENT_SIZE; i++) {
            recentQueue[i - 1] = recentQueue[i];
        }
        recentCount--;
    }

    // Add new at end
    recentQueue[recentCount++] = bookIndex;

    saveRecentToFile();
}

/* Display recently accessed books */
void displayRecentBooks() {
    if (recentCount == 0) {
        printf("No recently accessed books.\n");
        return;
    }

    printf("\nRecently Accessed Books:\n");
    for (int i = recentCount - 1; i >= 0; i--) {
        int idx = recentQueue[i];
        if (idx >= 0 && idx < bookCount) {
            printf("- %s\n", books[idx].title);
        }
    }
}

