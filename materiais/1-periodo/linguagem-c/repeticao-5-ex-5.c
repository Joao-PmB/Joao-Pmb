#include <stdio.h>
#include <math.h>

int main() {
    double x, termo = x, sinx = x, sinal = -1.0;
    int i, j;

    scanf("%lf", &x);

    for (i = 3; i <= 39; i += 2) {
        termo = 1.0;
        for (j = 1; j <= i; j++) {
            termo *= x / j;
        }
        sinx += sinal * termo;
        sinal *= -1;
    }

    printf("sin(x) série = %.6lf\n", sinx);
    printf("sin(x) real = %.6lf\n", sin(x));
    printf("diferença = %.6lf\n", fabs(sinx - sin(x)));
    return 0;
}
