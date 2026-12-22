#include <stdio.h>

int main() {
  int numeros[5];
  int invertidos[5];

  for(int i = 0; i < 5; i++) {
      scanf("%d", &numeros[i]);
  }

  for(int i = 0; i < 5; i++) {
      int numero = numeros[i];
      int invertido = 0;
      int resto;

      while(numero != 0) {
          resto = numero % 10;
          invertido = invertido * 10 + resto;
          numero = numero / 10;
      }

      invertidos[i] = invertido;
  }

  for(int i = 0; i < 5; i++) {
      printf("%d", invertidos[i]);
        if(i < 4) {
            printf(" ");
        }
    }

    printf("\n");

    return 0;
}
