#include <stdio.h>
#include <stdlib.h>

struct Poly {unsigned n; unsigned *p; };

struct Poly mult(struct Poly lhs, struct Poly rhs) {
	struct Poly ret = { rhs.n + lhs.n - 1, NULL };
	ret.p = calloc(ret.n, sizeof(unsigned));
	if (ret.p == NULL) abort();
	for (int i = 0; i < lhs.n; i++) {
		for (int j = 0; j < rhs.n; j++) {
			ret.p[i + j] += lhs.p[i] * rhs.p[j];
		}
	}

	return ret;
}

int main() {
    int res;
    struct Poly polys[2];
    for (int i = 0; i < 2; i++) {
		polys[i].n = 4;
        polys[i].p = calloc(polys[i].n, sizeof(unsigned));
		printf("input coefficients for %d polynome: ", i);
        res = scanf("%u%u%u%u", polys[i].p + 0, polys[i].p + 1, polys[i].p + 2, polys[i].p + 3);
        if (res != 4) {
            printf("%s\n", "Wrong input");
            abort();
        }
    }
	for (int i = 0; i < 2; i++) {
		for(int j = polys[i].n - 1; j >= 0; j--) {
			printf("%ux^%d", polys[i].p[j], j);
			if(j != 0) printf(" + ");
		}
		if (i < 1) printf(" *\n");
		else printf(" =\n");
	}

    struct Poly mult_res = mult(polys[0], polys[1]);
	for(int j = mult_res.n - 1; j >= 0; j--) {
		printf("%ux^%d", mult_res.p[j], j);
		if(j != 0) printf(" + ");
	}

	free(mult_res.p);
    return 0;
}
