#include <stdio.h>

int main() {
  int n;

  //quantos valores dos conjuntos.
  scanf("%d", &n);

  int conjunto1[n], conjunto2[n], conjuntoInter[2 * n];

  //valores do primeiro conjunto
  for(int i = 0; i < n; i++){
      scanf("%d", &conjunto1[i]);
  }

  //valores do segundo conjunto
  for(int i = 0; i < n; i++){
      scanf("%d", &conjunto2[i]);
  }

  //intercalação dos conjuntos ae
  for(int i = 0; i < n; i++){
      conjuntoInter[i * 2] = conjunto1[i];
      conjuntoInter[i * 2 + 1] = conjunto2[i];
    }

    // imprime na tela os conjuntos intercalados
    for(int i = 0; i < n * 2; i++){
        printf("%d\n", conjuntoInter[i]);
    }

    return 0;
}
