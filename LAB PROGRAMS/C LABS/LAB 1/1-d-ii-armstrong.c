/*
Print all Armstrong numbers from 1 to n using isArmstrong(n).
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

void ArmstrongSeries(int n) {
    for (int i = 1; i <= n; i++) {
        if (isArmstrong(i)) {
            printf("%d ", i);
        }
    }
    printf("\n");
}

int main(void) {
    int n;

    printf("Enter the upper limit: ");
    if (scanf("%d", &n) != 1 || n < 1) {
        printf("Please enter a positive integer.\n");
        return 1;
    }

    printf("Armstrong numbers from 1 to %d are: ", n);
    ArmstrongSeries(n);

    return 0;
}
