#include <assert.h>
#include <limits.h>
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

unsigned is_set_bit(char *p, int index) {
    int byte_index = index / CHAR_BIT;
    int bite_index = index % CHAR_BIT;
    return (p[byte_index] >> bite_index) & 1u;
}

void set_bit(char *p, int index) {
    int byte_index = index / CHAR_BIT;
    int bite_index = index % CHAR_BIT;

    p[byte_index] = p[byte_index] | (1u << bite_index);
}

unsigned is_prime(struct sieve_t s, unsigned n) {
    return (is_set_bit(s.sieve, n) == 1u) ? 0 : 1;
}

unsigned long long sieve_bound(unsigned num) {
    double dnum = num;
    double dres = dnum * (log(dnum) + log(log(dnum)));
    return (unsigned long long)round(dres) / CHAR_BIT;
}

struct sieve_t init_sieve(unsigned n) {
    unsigned long long bound = sieve_bound(n);
    char *p = calloc(bound, sizeof(char));
    if (p == NULL) {
        printf("%s\n", "Memmory is not allocated");
        abort();
    }

    for (int i = 2; i <= bound; i++) {
        if (is_set_bit(p, i) == 1u) continue;
        for (int j = i + i; j <= bound; j += i) {
            set_bit(p, j);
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
    struct sieve_t s = init_sieve(x);
    printf("%d", is_prime(s, x));
    free_sieve(&s);
    return 0;
}
