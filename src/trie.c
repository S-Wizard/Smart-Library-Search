#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/trie.h"
#include "../include/book.h"   // access books[]
extern Book books[];


/* Create and initialize a new Trie node */
TrieNode* createTrieNode() {
    TrieNode* node = (TrieNode*)malloc(sizeof(TrieNode));
    if (node == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    node->isEndOfWord = 0;
    node->bookIndex = -1;

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        node->children[i] = NULL;
    }

    return node;
}

/* Insert a book title into the Trie */
void insertTitle(TrieNode* root, const char* title, int bookIndex) {
    TrieNode* current = root;

    for (int i = 0; title[i] != '\0'; i++) {
        char ch = tolower(title[i]);

        /* Skip non-alphabet characters (spaces, symbols) */
        if (ch < 'a' || ch > 'z') {
            continue;
        }

        int index = ch - 'a';

        if (current->children[index] == NULL) {
            current->children[index] = createTrieNode();
        }

        current = current->children[index];
    }

    /* Mark end of word and store book index */
    current->isEndOfWord = 1;
    current->bookIndex = bookIndex;
}

/* Search for an exact book title */
int searchExactTitle(TrieNode* root, const char* title) {
    TrieNode* current = root;

    for (int i = 0; title[i] != '\0'; i++) {
        char ch = tolower(title[i]);

        if (ch < 'a' || ch > 'z') {
            continue;
        }

        int index = ch - 'a';

        if (current->children[index] == NULL) {
            return -1;   // Title not found
        }

        current = current->children[index];
    }

    if (current->isEndOfWord) {
        return current->bookIndex;
    }

    return -1;
}

/* Search and return the Trie node of a given prefix */
TrieNode* searchPrefixNode(TrieNode* root, const char* prefix) {
    TrieNode* current = root;

    for (int i = 0; prefix[i] != '\0'; i++) {
        char ch = tolower(prefix[i]);

        if (ch < 'a' || ch > 'z') {
            continue;
        }

        int index = ch - 'a';

        if (current->children[index] == NULL) {
            return NULL;   // Prefix not found
        }

        current = current->children[index];
    }

    return current;
}

/* DFS traversal to display all titles from a given prefix */
void displayFromPrefix(TrieNode* node, char* buffer, int depth) {
    if (node == NULL) {
        return;
    }

    if (node->isEndOfWord) {
        buffer[depth] = '\0';
        printf("%s\n", buffer);
    }

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i] != NULL) {
            buffer[depth] = (char)(i + 'a');
            displayFromPrefix(node->children[i], buffer, depth + 1);
        }
    }
}

void displayFromPrefixWithAvailability(
    TrieNode* node,
    char* buffer,
    int depth
) {
    if (node == NULL) {
        return;
    }

    if (node->isEndOfWord) {
        buffer[depth] = '\0';

        int idx = node->bookIndex;

        if (books[idx].copies > 0) {
            printf("%-25s [Available: %d]\n",
                    books[idx].title,
                    books[idx].copies);
        } else {
             printf("%-25s [Not Available]\n",
                    books[idx].title);
}

    }

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i] != NULL) {
            buffer[depth] = (char)(i + 'a');
            displayFromPrefixWithAvailability(
                node->children[i],
                buffer,
                depth + 1
            );
        }
    }
}

