#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

unsigned mul_mod(unsigned n, unsigned k, unsigned m) {
    printf("\t\tmul for %d and %d\n", n, k);
    unsigned mult = n % m;
    unsigned prod = 0;
    while (k > 0) {
        printf("\t\t%d\n", mult);
        if ((k % 2) == 1) {
            prod = (prod + mult) % m;
            k = k - 1;
        }
        mult = (mult + mult) % m;
        k = k / 2;
    }
    return prod;
}

unsigned pow_mod(unsigned n, unsigned k, unsigned m) {
    printf("\tpow for %d and %d\n", n, k);
    unsigned mult = n % m;
    unsigned prod = 1;
    while (k > 0) {
        printf("\t%d\n", mult);
        if ((k % 2) == 1) {
            prod = mul_mod(prod, mult, m);
            k = k - 1;
        }
        mult = mul_mod(mult, mult, m);
        k = k / 2;
    }
    return prod;
}

unsigned spow_mod(unsigned n, unsigned k, unsigned m) {
    printf("spow for %d and %d\n", n, k);
    unsigned mult = n % m;
    unsigned prod = n % m;
    while (k > 0) {
        printf("%d\n", mult);
        if ((k % 2) == 1) {
            prod = pow_mod(prod, mult, m);
            k = k - 1;
        }
        mult = pow_mod(mult, mult, m);
        k = k / 2;
    }
    return prod;
}

int main() {
    int x, y, z, res;
    res = scanf("%d%d%d", &x, &y, &z);
    if (res != 3 || y == 0) {
        printf("%s\n", "Wrong input");
        abort();
    }
    int spow_res = spow_mod(x, y, z);
    printf("%d\n", spow_res);

    return 0;
}
