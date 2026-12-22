#include <stdio.h>
#include <math.h>

int main(){
    float a;
    float sena = 0;

    for(a = 0.0; a<= 3.3; a = a + 0.3){
        sena = a - ((pow(a,3))/6) + ((pow(a,5))/120) - ((pow(a,7))/5040);
        printf("%f\n",sena);
    }
}
