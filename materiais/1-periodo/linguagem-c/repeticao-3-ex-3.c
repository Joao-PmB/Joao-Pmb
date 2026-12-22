#include <stdio.h>
#include <math.h>

int main(){
    int n;
    int somadivisores = 0;

    scanf("%d", &n);

    for(int i = 1; i < n; i++){
        if(n % i == 0){
            somadivisores += i;
        }
    }

    if(somadivisores == n){
        printf("%d é um numero perfeito.", n);
    }
    else {
        printf("%d nao e um numero perfeito.", n);
    }
}
