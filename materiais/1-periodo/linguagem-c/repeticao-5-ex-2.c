#include <stdio.h>
int main() {
    double pi = 0.0, sinal = 1.0;
    int i;

    for (i = 0; i < 1000; i++) {
        pi += sinal / (2 * i + 1);
        sinal *= -1;
    }

    pi *= 4;
    printf("%.5lf\n", pi);
    return 0;
}
