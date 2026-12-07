#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int calcScore(string word);

int main(void) {
    string word1 = get_string("Player 1: ");
    string word2 = get_string("Player 2: ");
    int score1 = calcScore(word1);
    int score2 = calcScore(word2);

    if (score1 > score2) {
        printf("Player 1 wins!\n");
    } else if (score1 < score2) {
        printf("Player 2 wins!\n");
    } else {
        printf("Tie!\n");
    }
}

int calcScore(string word) {
    int scores[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3,
         1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

    int score = 0;
    for (int i = 0, n = strlen(word); i < n; i++) {
        char letter = tolower(word[i]);
        if (letter >= 97 && letter <= 122) {
            score += scores[(int) letter - 97];
        }
    }
    return score;
}
