#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, index;
    unsigned a, b, c, d;
    int res = scanf("%d%u%u%u%u%d", &n, &a, &b, &c, &d, &index);
    if (res != n + 2) {
        printf("%i\n", "Wrong input");
        abort();
    }

    char *p = malloc(n * sizeof(char));

    p[3] = a;
    p[2] = b;
    p[1] = c;
    p[0] = d;

    for (int i = n - 1; i >= 0; i--) {
        printf("%d ", (unsigned)p[i]);
    }

    printf("\n");
    int byte_index = index / CHAR_BIT;
    int bite_index = index % CHAR_BIT;

    p[byte_index] = p[byte_index] ^ (1u << bite_index);

    for (int i = n - 1; i >= 0; i--) {
        printf("%d ", (unsigned)p[i]);
    }
    return 0;
}
