#include <limits.h>
#include <stdlib.h>
#include <stdio.h>

unsigned long long task(unsigned long long n, int i) {
    if (i > 32) return 0;
    printf("sum in %d iteration: %llu\n", i, n);
    int result = n * 2;
    return result + task(result, ++i);
}

int main() {
    task(1, 0);

    return 0;
}
