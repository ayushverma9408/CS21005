/*
Convert a signed integer (up to 12 decimal digits) into English words.
*/
#include <stdio.h>
#include <string.h>

const char *ones[] = {
    "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
    "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen",
    "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"
};
const char *tens[] = {
    "", "", "Twenty", "Thirty", "Forty", "Fifty",
    "Sixty", "Seventy", "Eighty", "Ninety"
};
const char *scale[] = {"", "Thousand", "Million", "Billion"};

void convertHundreds(int num, char *out) {
    if (num >= 100) {
        strcat(out, ones[num / 100]);
        strcat(out, " Hundred ");
        num %= 100;
    }

    if (num >= 20) {
        strcat(out, tens[num / 10]);
        strcat(out, " ");
        num %= 10;
    }

    if (num > 0 && num < 20) {
        strcat(out, ones[num]);
        strcat(out, " ");
    }
}

void numberToWords(long long n, char *out) {
    int parts[4] = {0};
    int count = 0;
    char groupWords[100] = "";

    out[0] = '\0';

    if (n == 0) {
        strcpy(out, "Zero");
        return;
    }

    if (n < 0) {
        strcat(out, "Negative ");
        n = -n; /* main() restricts input so this negation is safe */
    }

    while (n > 0 && count < 4) {
        parts[count++] = (int)(n % 1000);
        n /= 1000;
    }

    for (int i = count - 1; i >= 0; i--) {
        if (parts[i] == 0) {
            continue;
        }

        groupWords[0] = '\0';
        convertHundreds(parts[i], groupWords);
        strcat(out, groupWords);

        if (scale[i][0] != '\0') {
            strcat(out, scale[i]);
            strcat(out, " ");
        }
    }

    size_t len = strlen(out);
    if (len > 0 && out[len - 1] == ' ') {
        out[len - 1] = '\0';
    }
}

int main(void) {
    long long number;
    char result[1000];

    printf("Enter an integer (-999999999999 to 999999999999): ");
    if (scanf("%lld", &number) != 1 ||
        number < -999999999999LL || number > 999999999999LL) {
        printf("Invalid input or number outside the supported range.\n");
        return 1;
    }

    numberToWords(number, result);
    printf("In words: %s\n", result);

    return 0;
}
