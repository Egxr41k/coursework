#include <stdio.h>
#include <stdlib.h>

int print_eratosfen(unsigned n) {
    char *p = calloc(n + 2, sizeof(char));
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
    free(p);
    return 0;
}

int main() {
    int x, res;
    res = scanf("%d", &x);
    if (res != 1) {
        printf("%s\n", "Wrong input");
        abort();
    }
    int er_res = print_eratosfen(x);
    // printf("%d", er_res);
    return 0;
}
