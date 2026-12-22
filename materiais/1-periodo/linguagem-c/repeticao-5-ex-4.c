#include <stdio.h>
#include <math.h>

int main() {
    double x, termo = 1.0, cosx = 1.0, sinal = -1.0;
    int i, fat, j;

    scanf("%lf", &x);

    for (i = 2; i <= 38; i += 2) {
        termo = 1.0;
        for (j = 1; j <= i; j++) {
          termo *= x / j;
        }
        cosx += sinal * termo;
        sinal *= -1;
    }

    printf("cos(x) série = %.6lf\n", cosx);
    printf("cos(x) real = %.6lf\n", cos(x));
    printf("diferença = %.6lf\n", fabs(cosx - cos(x)));
    return 0;
}
