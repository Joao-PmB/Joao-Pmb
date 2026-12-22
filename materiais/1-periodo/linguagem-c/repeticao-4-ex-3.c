#include <stdio.h>

int main() {
    int num, i;
    unsigned long long fatorial = 1;

    scanf("%d", &num);

    if (num < 0) {
        printf("Número inválido\n");
        return 1;
    }

    for (i = 1; i <= num; i++) {
        fatorial *= i;
    }
    printf("%d! = %llu\n", num, fatorial);

    return 0;
}
