#include <stdio.h>
#include <stdlib.h>

int main() {

    int n1, n2, i, j, tamUniao, tamInter, existe;
    char opcao;

    do {

        printf("\nDigite o tamanho do conjunto A: ");
        scanf("%d", &n1);

        printf("Digite o tamanho do conjunto B: ");
        scanf("%d", &n2);

        int *A = malloc(n1 * sizeof(int));
        int *B = malloc(n2 * sizeof(int));
        int *uniao = malloc((n1 + n2) * sizeof(int));
        int *intersecao = malloc((n1 < n2 ? n1 : n2) * sizeof(int));

        if (A == NULL || B == NULL || uniao == NULL || intersecao == NULL) {
            return 1;
        }

        printf("\nDigite os elementos de A:\n");
        for (i = 0; i < n1; i++) {
            printf("A[%d]: ", i);
            scanf("%d", &A[i]);
        }

        printf("\nDigite os elementos de B:\n");
        for (i = 0; i < n2; i++) {
            printf("B[%d]: ", i);
            scanf("%d", &B[i]);
        }

        tamUniao = 0;

        for (i = 0; i < n1; i++) {
            uniao[tamUniao] = A[i];
            tamUniao++;
        }

        for (i = 0; i < n2; i++) {
            existe = 0;
            for (j = 0; j < n1; j++) {
                if (B[i] == A[j]) {
                    existe = 1;
                    break;
                }
            }
            if (existe == 0) {
                uniao[tamUniao] = B[i];
                tamUniao++;
            }
        }

        tamInter = 0;

        for (i = 0; i < n1; i++) {
            for (j = 0; j < n2; j++) {
                if (A[i] == B[j]) {
                    intersecao[tamInter] = A[i];
                    tamInter++;
                    break;
                }
            }
        }

        printf("\nConjunto A:\n");
        for (i = 0; i < n1; i++) {
            printf("%d ", A[i]);
        }

        printf("\n\nConjunto B:\n");
        for (i = 0; i < n2; i++) {
            printf("%d ", B[i]);
        }

        printf("\n\nUniao:\n");
        for (i = 0; i < tamUniao; i++) {
            printf("%d ", uniao[i]);
        }

        printf("\n\nIntersecao:\n");
        for (i = 0; i < tamInter; i++) {
            printf("%d ", intersecao[i]);
        }

        printf("\n");

        free(A);
        free(B);
        free(uniao);
        free(intersecao);

        printf("\nDeseja executar novamente? (s/n): ");
        scanf(" %c", &opcao);

    } while (opcao == 's' || opcao == 'S');

    return 0;
}
