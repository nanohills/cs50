#include <cs50.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

int findpos(string s, char query);
bool string_isalpha(string s);
bool contains_dupes(string s);
void replace(string plain, string key);

int main(int argc, string argv[]) {
    if (argc != 2) {
        printf("Usage: ./substitution key\n");
        return 1;
    }

    string key = argv[1];

    if (!string_isalpha(key)) {
        printf("Usage: ./substitution key\n");
        return 1;
    }

    if (strlen(key) != 26) {
        printf("Usage: ./substitution key\n");
        return 1;
    }

    if (contains_dupes(key)) {
        printf("Usage: ./substitution key\n");
        return 1;
    }

    string plain = get_string("plaintext:  ");


    replace(plain, key);
    return 0;
}


int findpos(string s, char query) {
    for (int i = 0, n = strlen(s); i < n; i++) {
        char ch = s[i];
        if (ch == query) {
            return i;
        }
    }
    return -1;
}

bool string_isalpha(string s) {
    for(int i = 0, n = strlen(s); i < n; i++) {
        if (!isalpha(s[i])) {
            return false;
        }
    }
    return true;
}

bool contains_dupes(string s) {
    int n = strlen(s);
    for (int i = 0; i < n; i++) {
        int count = 0;
        for (int j = 0; j < n; j++) {
            if (tolower(s[i]) == tolower(s[j])) {
                count++;
            }

            if (count > 1) {
                return true;
            }
        }
    }
    return false;
}

void replace(string plain, string key) {
    printf("ciphertext: ");
    string alphabet = "abcdefghijklmnopqrstuvwxyz";
    for (int i = 0, n = strlen(plain); i < n; i++) {
        char ch = plain[i];
        if isalpha(ch) {
            if (isupper(ch)) {
                printf("%c", toupper(key[findpos(alphabet, tolower(ch))]));
            } else {
                printf("%c", tolower(key[findpos(alphabet, tolower(ch))]));
            }
        } else {
            printf("%c", ch);
        }
    }
    printf("\n");
}
