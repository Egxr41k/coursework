#include <stdio.h>
#include <stdlib.h>

unsigned long long fib_mod(unsigned n, unsigned m) {
    unsigned long long first = 0ull, second = 1ull;
    int idx;
    if (n == 0) return 0ull;
    if (m == 0) return 0;
    for (idx = 2; idx <= n; ++idx) {
        unsigned long long tmp = second;
        second = (second + first) % m;
        first = tmp;
        printf("%llu ", second);
    }
    return second;
}

int main() {
    unsigned n, m;
    unsigned long long f;
    int res;
    res = scanf("%d%d", &n, &m);
    if (res != 2) {
        printf("%s\n", "Wrong input");
        abort();
    }
    f = fib_mod(n, m);
    // printf("%llu\n", f);
    return 0;
}
