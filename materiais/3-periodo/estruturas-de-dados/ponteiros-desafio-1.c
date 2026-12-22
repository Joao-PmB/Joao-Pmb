#include <stdio.h>
#include <stdlib.h>

int main(){
    char continuar;
    int da, db;

    do{

    printf("digita o tamanho do seu vetor a:");
    scanf("%d", &da);
    
    printf("digita o tamanho do seu vetor b:");
    scanf("%d", &db);

    double *A = malloc(da * sizeof(double));
    double *B = malloc(db * sizeof(double));
    double *C = malloc(da * sizeof(double));

    for(int i = 0; i < da; i++){
        printf("A[%d]", i);
        scanf("%lf", &A[i]);
    }
    
    for(int i = 0; i < db; i++){
        printf("B[%d]", i);
        scanf("%lf", &B[i]);
    }

    //somatorio de b aqui
    double somatorio = 0.0;
    for(int i = 0; i < db; i++){
        somatorio += B[i];
    }

    //equaçãozinha para o vetor c lá
    for(int i = 0; i < da; i++){
        C[i] = A[i] * somatorio;
    }

    //imprimindo o vetor c
    for(int i = 0; i < da; i++){
        printf("C[%d]: %.2lf\n", i, C[i]);
    } 

    free(A);
    free(B);
    free(C);

    printf("deseja executar novamente? (s/n)");
    scanf(" %c", &continuar);
}  while(continuar == 's' || continuar == 'S');

    return 0;
}