#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

int iabs(int x) { return (x < 0) ? -x : x; }

// Euclidian division: a = qb + r, 0 <= r < |b|
// C-style % operation: a == (a / b) * b + (a % ...
// We need proper euclidean division here
int eu_mod(int x, int y) {
    int r;
    assert(y != 0);
    r = x % y;
    if (r < 0) {
        r += iabs(y);
    }
    return r;
}

// rewrite to iterative
int chain_frac(int x, int y) {
    int q;
    assert(y != 0);
    q = eu_mod(x, y);
    printf("%d", x / y);
    if (q == 0) return y;
    return chain_frac(y, q);
}

int chain_frac_iter(int x, int y) {
    int q = y;
    for (; q != 0;) {
        printf("%d", x / y);
        q = eu_mod(x, y);
        x = y;
        y = q;
    }
    return y;
}

int main() {
    int x, y, res;
    res = scanf("%d%d", &x, &y);
    if (res != 2 || y == 0) {
        printf("%s\n", "Wrong input");
        abort();
    }
    int c = chain_frac(x, y);
    printf("\n");
    // printf("%d\n", c);
    int ci = chain_frac_iter(x, y);
    // printf("%d\n", ci);
    return 0;
}
