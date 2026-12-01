#include <stdio.h>

#define L1_CACHE_KB 32 
#define DATA_SIZE (256 * 1024)

char memory[65536];
char data[DATA_SIZE];

int main() {
    if (DATA_SIZE <= L1_CACHE_KB * 1024) {
        return 1;
    }

    setbuf(stdin, NULL);

    unsigned long long N = 0;
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (ch >= '0' && ch <= '9') {
            N = N * 10 + (ch - '0');
        }
    }
    unsigned long long sum = 0;
    for (unsigned long long i = 1; i <= N; i++) {
        sum += i;
        memory[i % 65536] = i % 256;
        data[i % DATA_SIZE] = (sum + i) % 256;
    }
    if (sum == 0) {
        putchar('0');
    } else {
        char digits[25];
        int count = 0;
        while (sum > 0) {
            digits[count] = (sum % 10) + '0';
            sum /= 10;
            count++;
        }
        while (count > 0) {
            count--;
            putchar(digits[count]);
        }
    }
    putchar('\n');

    return 0;
}