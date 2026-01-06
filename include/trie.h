#ifndef TRIE_H
#define TRIE_H

#define ALPHABET_SIZE 26

/* Trie Node structure */
typedef struct TrieNode {
    struct TrieNode* children[ALPHABET_SIZE];
    int isEndOfWord;
    int bookIndex;   // Index of book in books[] array
} TrieNode;

/* Trie functions */
TrieNode* createTrieNode();
void insertTitle(TrieNode* root, const char* title, int bookIndex);
int searchExactTitle(TrieNode* root, const char* title);
TrieNode* searchPrefixNode(TrieNode* root, const char* prefix);
void displayFromPrefixWithAvailability(
    TrieNode* node,
    char* buffer,
    int depth
);
#endif
