#include <stdio.h>
#include <math.h>

int main(){
    int n;
    int i = 1;
    int contador = 0;

    scanf("%d", &n);

    while(i<=n){
        if(n % i == 0){
            contador++;
        }
        i += 1;
    }

    if(contador == 2){
        printf("%d e PRIMO",n);
    }

    else {
        printf("%d não e PRIMO", n);
    }
}
