#include <cs50.h>
#include <stdio.h>

int calc_coins(int change);

int main(void) {
    int change = 0;
    do {
        change = get_int("Change owed: ");
    } while (change < 0);

    int coins = calc_coins(change);

    printf("%i\n", coins);
}

int calc_coins(int change) {
    int coins = 0;

    coins += change / 25;
    change -= (change / 25) * 25;

    coins += change / 10;
    change -= (change / 10) * 10;

    coins += change / 5;
    change -= (change / 5) * 5;

    coins += change / 1;
    change -= (change / 1) * 1;

    return coins;
}
