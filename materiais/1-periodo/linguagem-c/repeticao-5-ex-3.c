#include <stdio.h>
#include <math.h>

int main() {
    double x, termo = 1.0, resultado = 1.0;
    int i = 1;

    scanf("%lf", &x);

    while (fabs(exp(x) - resultado) > 0.0001) {
        termo *= x / i;
        resultado += termo;
        i++;
    }

    printf("x = %.4lf\n", x);
    printf("Série = %.5lf\n", resultado);
    printf("exp(x) = %.5lf\n", exp(x));
    printf("Termos = %d\n", i);
    return 0;
}
