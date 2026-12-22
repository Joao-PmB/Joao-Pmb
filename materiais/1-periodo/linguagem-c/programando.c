#include <stdio.h>
#include <stdbool.h>


void lerVetorA(int conjuntoA[], const int tamanho){
    int pos = 0;

    for(pos = 0; pos < tamanho; pos++){
        printf("Digite um valor do conjuntoA:");
        scanf("%d", &conjuntoA[pos]);
    }
}

void lerVetorB(int conjuntoB[], const int tamanho){
    int pos = 0;

    for(pos = 0; pos < tamanho; pos++){
        printf("Digite um valor do conjuntoB:");
        scanf("%d", &conjuntoB[pos]);
    }
}

bool buscarElemento(int conjuntoA[],int conjuntoB[],const int tamanho){
    int posA = 0;
    int posB = 0;
    int numeroComum = 0;

    for(posA = 0; posA < tamanho; posA++){
        posB= 0;

        while(posB < tamanho){
            if(conjuntoA[posA] == conjuntoB[posB]){
                numeroComum++;
            }
            posB++;
        }
    }

    if(numeroComum == tamanho){
        return true;
    } else{
        return false;
    }
}

bool ehIdentico(int conjuntoA[],int conjuntoB[],const int tamanho){
    if(!buscarElemento(conjuntoA,conjuntoB,tamanho)){
        return false;
    }
    return true;
}



int main() {
    const int tamanho = 5;
    int conjuntoA[tamanho];
    int conjuntoB[tamanho];

    lerVetorA(conjuntoA,tamanho);
    lerVetorB(conjuntoB,tamanho);

    if(ehIdentico(conjuntoA,conjuntoB,tamanho)){printf("sao identicos");}
    else{printf("nao sao identicos");}

    return 0;
}