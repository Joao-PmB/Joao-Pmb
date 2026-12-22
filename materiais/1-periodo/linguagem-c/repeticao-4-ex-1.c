#include <stdio.h>

int main() {
    int num;

    for (num = 1000; num <= 9999; num++) {
        int parte1 = num / 100;
        int parte2 = num % 100;
        int soma = parte1 + parte2;

        if (soma * soma == num) {
            printf("%d\n", num);
        }
    }

    return 0;
}
