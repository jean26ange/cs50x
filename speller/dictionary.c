// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

// To count words in hash table
unsigned int size_count = 0;

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
// const unsigned int N = 26;
const unsigned int N = (25 * LENGTH) + 1;

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // TODO

    // Hash the word to obtain its hash value
    unsigned int index = hash(word);

    // Search the hash table at the location specified by the word's hash value
    node *cursor = table[index];
    while (cursor != NULL)
    {
        if (strcasecmp(word, cursor->word) == 0)
        {
            // Return true if the word is found
            return true;
        }

        cursor = cursor->next;
    }

    // Return false if no word is found
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    unsigned int index = 0;
    for (int i = 0, len = strlen(word); i < len; i++)
    {
        index += toupper(word[i]) - 'A';
    }

    return index % N;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // TODO

    // Open dictionary file
    FILE *source = fopen(dictionary, "r");
    if (source == NULL)
    {
        return false;
    }

    // Read strings from file one at time
    char *s = malloc(sizeof(char) * (LENGTH + 1));
    if (s == NULL)
    {
        fclose(source);
        return false;
    }

    while (fscanf(source, "%s", s) != EOF)
    {
        // Update 'size_count'
        size_count++;

        // Create a new node
        node *n = malloc(sizeof(node));
        if (n == NULL)
        {
            free(s);
            fclose(source);
            return false;
        }

        // Copy word into node
        strcpy(n->word, s);
        n->next = NULL;

        // Hash word to obtain a hash value
        unsigned int index = hash(n->word);

        // Insert node into hash table at that location
        node *tmp = table[index];
        n->next = tmp;
        table[index] = n;
    }

    free(s);

    // Close the dictionary file
    fclose(source);

    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    return size_count;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // TODO
    for (int j = 0; j < N; j++)
    {
        node *cursor = table[j];

        while (cursor != NULL)
        {
            node *tmp = cursor;
            cursor = cursor->next;
            free(tmp);
        }
    }

    return true;
}
