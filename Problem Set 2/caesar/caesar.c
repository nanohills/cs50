#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool only_digits(string s);
void encrypt(string plain, int key);

int main(int argc, string argv[]) {
    if (argc != 2) {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    if (!only_digits(argv[1])) {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    int key = atoi(argv[1]);

    string plaintext = get_string("plaintext:  ");
    encrypt(plaintext, key);
}

bool only_digits(string s) {
    for (int i = 0, n = strlen(s); i < n; i++) {
        if (!isdigit(s[i])) {
            return false;
        }
    }
    return true;
}

void encrypt(string plain, int key) {
    int n = strlen(plain);
    char cipher[n + 1];
    cipher[n] = '\0';

    for (int i = 0; i < n; i++) {
        int ch = plain[i];
        int ci = ch;
        if (isalpha(ch)) {
            if (isupper(ch)) {
                ci = (((int) ch + key - 65) % 26) + 65;
            } else {
                ci = (((int) ch + key - 97) % 26) + 97;
            }
        }
        cipher[i] = (char) ci;
    }

    printf("ciphertext: %s\n", cipher);
}
