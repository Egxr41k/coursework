#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

unsigned long long nearest_fib(unsigned n) {
    unsigned long long first = 0ull, second = 1ull;
    if (n == 0) return 0ull;
    for (; second < n;) {
        unsigned long long tmp = second;
        second = second + first;
        // printf("%d", second);
        first = tmp;
    }
    return first;
}

int print_converted(unsigned int n) {
    unsigned long long second = nearest_fib(n);
    unsigned long long first = nearest_fib(second);
    if (n == first + second) {
        n = 0;
        printf("%llu : %d\n", first + second, 1);
    }

    for (; second > 0;) {
        printf("%llu : ", second);

        if (second <= n) {
            n = n - second;
            printf("%d ", 1);
        } else {
            printf("%d ", 0);
        }

        unsigned long long tmp = first;
        first = second - first;
        second = tmp;

        printf("\n");
    }
}

int main() {
    int x, y, g, res;
    res = scanf("%d", &x);
    if (res != 1) {
        printf("%s\n", "Wrong input");
        abort();
    }
    print_converted(x);
    return 0;
}
