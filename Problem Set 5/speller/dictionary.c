// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// Chose a random prime number around ~15k
const unsigned int N = 14009;

// Hash table
node *table[N];

bool loaded = false;
unsigned int n_words = 0;

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    char lower[LENGTH + 1];
    strcpy(lower, word);

    for (int i = 0; lower[i] != '\0'; i++)
    {
        lower[i] = tolower((unsigned char) lower[i]);
    }

    unsigned int index = hash(lower);

    for (node *n = table[index]; n != NULL; n = n->next)
    {
        if (strcmp(n->word, lower) == 0)
        {
            return true;
        }
    }

    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    unsigned long final_hash = 1;

    for (int i = 0, n = strlen(word); i < n; i++)
    {
        final_hash = ((final_hash * 10) + (unsigned char) word[i]) % N;
    }

    return final_hash;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // to make load() idempotent
    unload();

    FILE *fp = fopen(dictionary, "r");

    if (!fp) return false;

    char word[LENGTH + 1];

    while (fscanf(fp, "%45s", word) == 1)
    {
        for (int i = 0, len = strlen(word); i < len; i++)
        {
            word[i] = tolower((unsigned char) word[i]);
        }

        node *n = malloc(sizeof(node));
        if (!n)
        {
            unload();
            fclose(fp);
            return false;
        }

        strcpy(n->word, word);
        n_words++;

        unsigned int index = hash(word);

        n->next = table[index];
        table[index] = n;
    }

    if (ferror(fp))
    {
        unload();
        fclose(fp);
        return false;
    }

    fclose(fp);
    loaded = true;
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    if (!loaded) return 0;

    return n_words;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    for (int i = 0; i < N; i++)
    {
        node *n = table[i];
        while (n != NULL)
        {
            node *next = n->next;
            free(n);
            n = next;
        }
        table[i] = NULL; // for dangling pointer
    }

    loaded = false;
    return true;
}
