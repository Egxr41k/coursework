#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

int first_lcm(unsigned a, unsigned b) {
    int i;
    for (i = b;; i++) {
        int j;
        for (j = a; j < b; j++) {
            if ((i % j) != 0) break;
        }
        if (j == b) break;
    }
    return i;
}

int iabs(int x) { return (x < 0) ? -x : x; }

int eu_mod(int x, int y) {
    int r;
    assert(y != 0);
    r = x % y;
    if (r < 0) {
        r += iabs(y);
    }
    return r;
}

int gcd(int x, int y) {
    int q;
    assert(y != 0);
    q = eu_mod(x, y);
    if (q == 0) return y;
    return gcd(y, q);
}

int second_lcm(unsigned a, unsigned b) {
    if (a == b) return a;  // база: НОК одного числа = само число
    return (b * second_lcm(a, b - 1)) / gcd(b, second_lcm(a, b - 1));
}

int main() {
    unsigned x;
    int res = scanf("%u", &x);
    if (res != 1) {
        printf("%s\n", "Wrong input");
        abort();
    }
    int fl = first_lcm(2, x);
    printf("%d\n", fl);

    int sl = second_lcm(2, x);
    printf("%d\n", sl);
    return 0;
}
