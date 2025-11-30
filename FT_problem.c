#include <stdio.h>
#include <stdlib.h>
#include <time.h>

unsigned pow_mod(unsigned n, unsigned k, unsigned m) {
    unsigned mult = n % m;
    unsigned prod = 1;
    while (k > 0) {
        if ((k % 2) == 1) {
            prod = prod * mult % m;
            k = k - 1;
        }
        mult = mult * mult % m;
        k = k / 2;
    }
    return prod;
}

int test_ferma(unsigned n, unsigned k) {
    srand(time(NULL));
    for (int i = 0; i < k; i++) {
        unsigned a = rand() % n;
        if (pow_mod(a, n - 1, n) != 1u) return 0;
    }
    return 1;
}

int main() {
    int x, y, g, res;
    res = scanf("%u", &x);
    if (res != 1) {
        printf("%s\n", "Wrong input");
        abort();
    }
    int test_res = test_ferma(x, 20);
    printf("%d", test_res);
    return 0;
}
