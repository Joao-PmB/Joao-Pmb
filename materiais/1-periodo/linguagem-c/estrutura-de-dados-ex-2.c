#include <stdio.h>

int main() {
    int n;

    // quantos valores para os conjuntos aer
    scanf("%d", &n);

    int conjunto1[n], conjunto2[n], conjuntoFinal[2 * n];

    for (int i = 0; i < n; i++) {
        scanf("%d", &conjunto1[i]);
    }

    for (int i = 0; i < n; i++) {
        scanf("%d", &conjunto2[i]);
    }

    int i = 0, j = 0, k = 0;
while (i < n && j < n) {
    if (conjunto1[i] <= conjunto2[j]) {
        conjuntoFinal[k] = conjunto1[i];
        i++;
    } else {
        conjuntoFinal[k] = conjunto2[j];
        j++;
    }
    k++;
}

while (i < n) {
    conjuntoFinal[k] = conjunto1[i];
    i++;
    k++;
}

while (j < n) {
    conjuntoFinal[k] = conjunto2[j];
    j++;
    k++;
}

for (int i = 0; i < 2 * n; i++) {
    printf("%d ", conjuntoFinal[i]);
}
    printf("\n");

    return 0;
}
