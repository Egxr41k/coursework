#include <stdio.h>
#include <stdlib.h>

int is_prime(unsigned n) {
    if (n < 2) return 0;
    for (int j = 2; j * j <= n; ++j) {
        if ((n % j) == 0) return 0;
    }
    return 1;
}

int n_prime(unsigned n) {
    int result = 0;
    for (int i = 0; i < n;) {
        if (is_prime(result) == 1) {
            i++;
        }
        result++;
    }
    return result - 1;
}

int main() {
    int x, res;
    res = scanf("%d", &x);
    if (res != 1) {
        printf("%s\n", "Wrong input");
        abort();
    }
    int prime_res = n_prime(x);
    printf("%d", prime_res);
    return 0;
}
