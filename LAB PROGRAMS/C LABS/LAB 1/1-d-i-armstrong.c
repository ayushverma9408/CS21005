/*
Check whether a given non-negative integer is an Armstrong number.
An Armstrong number equals the sum of each digit raised to the number of digits.
*/
#include <stdio.h>

long long powerInt(int base, int exp) {
    long long result = 1;
    for (int i = 0; i < exp; i++) {
        result *= base;
    }
    return result;
}

int isArmstrong(int n) {
    if (n < 0) {
        return 0;
    }

    int temp = n;
    int digits = 0;
    long long sum = 0;

    /* Count digits. The do-while also treats 0 as a one-digit number. */
    do {
        digits++;
        temp /= 10;
    } while (temp > 0);

    temp = n;
    while (temp > 0) {
        int rem = temp % 10;
        sum += powerInt(rem, digits);
        temp /= 10;
    }

    return sum == n;
}

int main(void) {
    int n;

    printf("Enter a number: ");
    if (scanf("%d", &n) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    if (isArmstrong(n)) {
        printf("%d is an Armstrong number.\n", n);
    } else {
        printf("%d is not an Armstrong number.\n", n);
    }

    return 0;
}
