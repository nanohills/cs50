#include <cs50.h>
#include <stdio.h>

int main(void) {
    long num_input = 0;
    do {
        num_input = get_long("Number: ");
    } while (num_input < 0);

    long num = num_input;
    int total = 0;

    int counter = 1;
    while (num != 0) {
        int last = num % 10;
        num = (num - last)/10;

        if (counter % 2 == 0) {
            int two_times_last = 2*last;
            int first_digit = two_times_last % 10;
            int second_digit = ((two_times_last % 100) - two_times_last % 10)/10;

            total += first_digit + second_digit;
        } else {
            total += last;
        }

        counter++;
    }

    long first_digit = num_input;
    while (first_digit >= 10) first_digit /= 10;
    long first_two_digits = num_input;
    while (first_two_digits >= 100) first_two_digits /= 10;

    counter--;
    if (total%10 == 0) {
        if (counter == 15 && (first_two_digits == 34 || first_two_digits == 37)) {
            printf("AMEX\n");
        } else if (counter == 13 && first_digit == 4) {
            printf("VISA\n");
        } else if (counter == 16) {
            if (first_digit == 4) {
                printf("VISA\n");
            } else if (first_two_digits >= 51 && first_two_digits <= 55){
                printf("MASTERCARD\n");
            } else {
                printf("INVALID\n");
            }
        } else {
            printf("INVALID\n");
        }
    } else {
            printf("INVALID\n");
    }
}
