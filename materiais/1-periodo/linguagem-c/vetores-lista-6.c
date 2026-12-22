#include <stdio.h>

int main() {
    int numeros[10];
    int fatoriais[10];

    for(int i = 0; i < 10; i++) {
        scanf("%d", &numeros[i]);
    }

    for(int i = 0; i < 10; i++) {
        int numero = numeros[i];
        int fatorial = 1;

        for(int j = 1; j <= numero; j++) {
            fatorial = fatorial * j;
        }
        fatoriais[i] = fatorial;
    }

    for(int i = 0; i < 10; i++) {
        printf("%d", fatoriais[i]);
        if(i < 9) {
            printf(" ");
        }
    }

    printf("\n");

    return 0;
}
