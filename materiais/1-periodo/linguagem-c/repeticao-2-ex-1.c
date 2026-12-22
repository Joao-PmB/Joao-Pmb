#include <stdio.h>

int main(){
    int n1= 0, n2 = 1, proxTermo, n;

    scanf("%d", &n);

    for(int i = 1; i <= n; i++){
        printf("%d",n1);
        if(i<n){
            printf(" ");
        }
        proxTermo = n1 + n2;
        n1 = n2;
        n2 = proxTermo;
    }
}