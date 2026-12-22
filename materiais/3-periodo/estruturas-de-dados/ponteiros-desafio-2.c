#include <stdio.h>
#include <stdlib.h>

int main(){
    int da, db;
    char continuar;

    do{
        printf("tamanho do vetor A: ");
        scanf("%d", &da);
        
        printf("tamanho do vetor B: ");
        scanf("%d", &db);

        float *A = malloc(da * sizeof(float));
        float *B = malloc(db * sizeof(float));
        float *C = malloc(da * sizeof(float));

        for(int i = 0; i < da; i++){
        printf("A[%d]", i);
        scanf("%f", &A[i]);
        }
    
        for(int i = 0; i < db; i++){
        printf("B[%d]", i);
        scanf("%f", &B[i]);
        }

        //imprimindo vetores
        printf("====Vetor A====\n");
        for(int i = 0; i < da; i++){
            printf("%.1f ", A[i]);
        }
        
        printf("\n====Vetor B====\n");
        for(int i = 0; i < db; i++){
            printf("%.1f ", B[i]);
        }
        
        if(da == db){
            printf("\n====Vetor C====\n");
            for(int i = 0; i < db; i++){
                printf("%.1f ", A[i] + B[i]);
            }

        }

        free(A);
        free(B);
        free(C);

        printf("deseja executar novamente? (s/n)");
        scanf(" %c", &continuar);
    }while(continuar == 's' || continuar == 'S');

    return 0;
}