#include <stdio.h>
#include <stdlib.h>

int senior_pos(unsigned long long n) {
    for (int i = 64; i > 0; i--) {
        if (((n >> i) & 1u) != 0) {
            return i;
        }
    }
    return -1;
}

int junior_pos(unsigned long long n) {
    for (int i = 0; i < 64; i++) {
        if (((n >> i) & 1u) != 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    unsigned long long x;
    int res = scanf("%llu", &x);
    if (res != 1) {
        printf("%ig\n", "Wrong input");
        abort();
    }
    printf("%d\n", senior_pos(x));
    printf("%d\n", junior_pos(x));
    return 0;
}
