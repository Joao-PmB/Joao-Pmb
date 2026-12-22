#include <stdio.h>
#include <math.h>

int main() {
    int n = 0;
    int flag = 0;

    for(int i = 0;flag == 0; i++){
        scanf("%d", &n);
        if(n == 0){
            flag++;
        }

        int M[n][n];

            for(int i = 0; i < n; i++){
                for(int j = 0; j < n; j++){
                    printf("%lf", pow(2,(i + j)));
                    if(M[n-1][n-1]){
                        printf("");
                    }else{printf(" ");}
                }
            }
    }
        
            
        
    
    

    return 0;
}
