#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

struct sieve_t {
    unsigned size;
    unsigned char *sieve;
};

void free_sieve(struct sieve_t *s) {
    free(s->sieve);
    s->sieve = 0;
    s->size = 0;
}

unsigned is_prime(struct sieve_t s, unsigned n) {
    assert(n < s.size);
    return (s.sieve[n] == 1) ? 0 : 1;
}

unsigned long long sieve_bound(unsigned num) {
    assert(num < 20);
    double dnum = num;
    double dres = dnum * (log(dnum) + log(log(dnum)));
    return (unsigned long long)round(dres);
}

struct sieve_t init_sieve(unsigned n) {
    unsigned long long bound = sieve_bound(n);
    char *p = calloc(bound, sizeof(char));
    if (p == NULL) {
        printf("%s\n", "Memmory is not allocated");
        abort();
    }

    for (int i = 2; i <= n; i++) {
        printf("%d ", (int)p[i]);
        if (p[i] == 1) continue;
        for (int j = i + i; j <= n; j += i) {
            p[j] = 1;
        }
    }

    struct sieve_t s;
    s.size = bound;
    s.sieve = p;
    return s;
}

int main() {
    int x, res;
    res = scanf("%d", &x);
    if (res != 1) {
        printf("%s\n", "Wrong input");
        abort();
    }
    struct sieve_t s = init_sieve(100);
    assert(is_prime(s, 97) == 1);
    free_sieve(&s);
    return 0;
}
