#include <stdio.h>
#include <math.h>

int main() {
    double pi = 0.0, termo, sinal = 1.0;
    int i = 0;

    do {
      termo = sinal / (2 * i + 1);
      pi += termo;
      sinal *= -1;
      i++;
    } while (fabs(termo) >= 0.0001);

    pi *= 4;
    printf("%.5lf\n", pi);
    return 0;
}
