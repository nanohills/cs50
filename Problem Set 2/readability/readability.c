#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int countLetters(string txt);
int countWords(string txt);
int countSentences(string txt);
int calcIndex(string txt);
// int calcGrade(string para);

int main(void) {
    string text = get_string("Text: ");

    int letters = countLetters(text);
    int words = countWords(text);
    int sentences = countSentences(text);

    const float L = (letters/(float)words) * 100;
    const float S = (sentences/(float)words) * 100;
    int index = round((0.0588 * L) - (0.296 * S) - (15.8));

    if (index < 0) {
        printf("Before Grade 1\n");
    } else if (index > 16) {
        printf("Grade 16+\n");
    } else {
        printf("Grade %i\n", index);
    }
}

int countLetters(string txt) {
    int letters = 0;
    for (int i = 0, n = strlen(txt); i < n; i++) {
        if (isalpha(txt[i])) {
            letters++;
        }
     }
     return letters;
}

int countWords(string txt) {
    int words = 1;

    bool prevCharWasSpace = false;
    for (int i = 0, n = strlen(txt); i < n; i++) {
        char ch = txt[i];
        if (ch == ' ') {
            words++;
        }
    }

    return words;
}

int countSentences(string txt) {
    int sentences = 0;

    for (int i = 0, n = strlen(txt); i < n; i++) {
        char ch = txt[i];
        if ((ch == '.' || ch == '?' || ch == '!')) {
            sentences++;
        }
    }

    return sentences;
}

int calcIndex(string txt) {
    return 0;
}
