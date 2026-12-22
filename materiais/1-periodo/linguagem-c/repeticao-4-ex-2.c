#include <stdio.h>

int main() { int num, i; int eTriangular = 0;

scanf("%d", &num);

for (i = 1; i * (i + 1) * (i + 2) <= num; i++) {
    if (i * (i + 1) * (i + 2) == num) {
        eTriangular = 1;
        break;
    }
}
if (eTriangular) {
    printf("Número Triangular\n");
} else {
    printf("Número não Triangular\n");
}

return 0;

}
