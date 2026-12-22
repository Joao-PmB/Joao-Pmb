#include <stdio.h>

int main() {

  int conjunto[5],maior = 0,soma = 0;
  int menor = conjunto[0];

  for(int i = 0; i < 5; i++){
      scanf("%d", &conjunto[i]);

      soma += conjunto[i];

      if (i == 0){
          menor = conjunto[i];
          maior = conjunto[i];
      }

      if(conjunto[i] > maior){
          maior = conjunto[i];
      }

      if (conjunto[i] < menor){
          menor = conjunto[i];
      }
  }
    printf("Amplitude: %d\n", maior - menor);
    printf("Média Aritmética: %d\n", soma / 5);
  printf("Conjunto Inverso: %d %d %d %d %d\n", conjunto[4], conjunto[3], conjunto[2],
conjunto[1], conjunto[0]);

    return 0;
}
