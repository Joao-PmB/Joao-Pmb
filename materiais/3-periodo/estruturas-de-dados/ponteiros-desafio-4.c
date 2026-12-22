#include <stdio.h>
#include <stdlib.h>

int main() {

    int qtdMesas, codigo, lugares, i, totalLugares, reservados = 0;

    do {
        printf("Informe a quantidade de mesas (50 a 200): ");
        scanf("%d", &qtdMesas);
    } while (qtdMesas < 50 || qtdMesas > 200);

    int *mesas = malloc(qtdMesas * sizeof(int));

    if (mesas == NULL) {
        return 1;
    }

    for (i = 0; i < qtdMesas; i++) {
        mesas[i] = 6;
    }

    totalLugares = qtdMesas * 6;

    while (1) {

        if (reservados == totalLugares) {
            break;
        }

        printf("\nDigite o codigo da mesa (1 a %d) ou 0 para sair: ", qtdMesas);
        scanf("%d", &codigo);

        if (codigo == 0) {
            break;
        }

        if (codigo < 1 || codigo > qtdMesas) {
            continue;
        }

        printf("Digite a quantidade de lugares ae: ");
        scanf("%d", &lugares);

        //cod das reservas aq
        if (lugares <= mesas[codigo - 1]) {
            mesas[codigo - 1] -= lugares;
            reservados += lugares;
            printf("reserva realizada com sucesso!!!\n");
        } else {
            printf("nao ha lugares suficiente na mesa pretendida\n");
        }
    }

    free(mesas);

    return 0;
}
