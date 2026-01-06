#ifndef BOOK_H
#define BOOK_H

#define MAX_BOOKS 1000
#define MAX_TITLE_LEN 100
#define MAX_AUTHOR_LEN 100
#define MAX_CATEGORY_LEN 50
#define RECENT_SIZE 5

/* Recently accessed books queue */
void addToRecent(int bookIndex);
void displayRecentBooks();

/* Recent access persistence */
void loadRecentFromFile();
void saveRecentToFile();

/* Structure to store book details */
typedef struct {
    int id;
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    char category[MAX_CATEGORY_LEN];
    int copies;
    int borrowCount;
} Book;

/* Global book storage */
extern Book books[MAX_BOOKS];
extern int bookCount;

/* Book-related functions */
void addBook();
void displayBook(int index);
void borrowBook();
void returnBook();

/* File handling */
void loadBooksFromFile();
void saveBooksToFile();

#endif
