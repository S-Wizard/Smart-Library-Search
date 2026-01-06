#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/book.h"
#include "../include/trie.h"


/* Global Trie root */
TrieNode* root;

void runCommandMode(int argc, char* argv[]) {
    if (strcmp(argv[1], "search") == 0 && argc == 3) {
        int index = searchExactTitle(root, argv[2]);
        if (index == -1) {
            printf("Book not found\n");
        } else {
            displayBook(index);
            addToRecent(index);
        }
        return;
    }

    if (strcmp(argv[1], "prefix") == 0 && argc == 3) {
        char buffer[100];
        TrieNode* node = searchPrefixNode(root, argv[2]);
        if (!node) {
            printf("No matching books\n");
            return;
        }
        strcpy(buffer, argv[2]);
        displayFromPrefixWithAvailability(node, buffer, strlen(buffer));
        return;
    }

    if (strcmp(argv[1], "borrow") == 0 && argc == 3) {
        int index = searchExactTitle(root, argv[2]);
        if (index == -1) {
            printf("Book not found\n");
            return;
        }
        if (books[index].copies > 0) {
            books[index].copies--;
            books[index].borrowCount++;
            addToRecent(index);
            saveBooksToFile();
            printf("Borrowed successfully\n");
        } else {
            printf("No copies available\n");
        }
        return;
    }

    if (strcmp(argv[1], "return") == 0 && argc == 3) {
        int index = searchExactTitle(root, argv[2]);
        if (index == -1) {
            printf("Book not found\n");
            return;
        }
        books[index].copies++;
        addToRecent(index);
        saveBooksToFile();
        printf("Returned successfully\n");
        return;
    }

    if (strcmp(argv[1], "recent") == 0) {
        displayRecentBooks();
        return;
    }

    printf("Invalid command\n");
}

/* Display prefix search results */
void searchByPrefix() {
    char prefix[100];
    char buffer[100];

    getchar();  // clear newline
    printf("Enter title prefix: ");
    fgets(prefix, sizeof(prefix), stdin);
    prefix[strcspn(prefix, "\n")] = '\0';

    TrieNode* prefixNode = searchPrefixNode(root, prefix);

    if (prefixNode == NULL) {
        printf("No books found with this prefix.\n");
        return;
    }

    strcpy(buffer, prefix);
    printf("Matching book titles:\n");
    displayFromPrefixWithAvailability(
    prefixNode,
    buffer,
    strlen(prefix)
);

}

/* Display all books alphabetically */
void displayAllBooks() {
    char buffer[100];
    printf("All books in library:\n");
    displayFromPrefixWithAvailability(root, buffer, 0);
}

int main(int argc, char* argv[]) {
    int choice;

    /* Initialize Trie root */
    root = createTrieNode();
    /* Load saved books */
    loadBooksFromFile();
    loadRecentFromFile();

    if (root == NULL) {
        return 1;
    }
    if (argc > 1) {
        runCommandMode(argc, argv);
        return 0;
    }

    while (1) {
        printf("\n===== Smart Library Search System =====\n");
        printf("1. Add Book\n");
        printf("2. Search Book (Exact Title)\n");
        printf("3. Search Book (Prefix)\n");
        printf("4. Borrow Book\n");
        printf("5. Return Book\n");
        printf("6. Display All Books\n");
        printf("7. View Recently Accessed Books\n");
        printf("8. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2: {
                char title[100];
                getchar();  // clear newline
                printf("Enter full book title: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = '\0';

                int index = searchExactTitle(root, title);
                if (index == -1) {
                    printf("Book not found.\n");
                } else {
                    displayBook(index);
                    addToRecent(index);
                }
                break;
            }

            case 3:
                searchByPrefix();
                break;

            case 4:
                borrowBook();
                break;

            case 5:
                returnBook();
                break;

            case 6:
                displayAllBooks();
                break;
            
            case 7:
                displayRecentBooks();
             break;

            case 8:
                printf("Exiting system...\n");
                exit(0);

            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
