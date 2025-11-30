#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define N 3

struct Matrix {
    int row;
    int column;
    unsigned **data;
};

void *safe_malloc(size_t count, size_t elem_size) {
    void *p = malloc(count * elem_size);
    if (!p) {
        printf("Memory not allocated\n");
        abort();
    }
    return p;
}

void init_from_stdin(struct Matrix *matrix) {
    printf("Enter the number of rows and columns: ");
    scanf("%d %d", &matrix->row, &matrix->column);

    matrix->data = safe_malloc(matrix->row, sizeof(unsigned *));

    for (int r = 0; r < matrix->row; r++) {
        printf("Enter %d numbers for the string %d: ", matrix->column, r);
        unsigned *row = safe_malloc(matrix->column, sizeof(unsigned));

        for (int c = 0; c < matrix->column; c++) {
            unsigned temp;
            if (scanf("%u", &temp) != 1) {
                printf("Wrong input!\n");
                abort();
            }
            row[c] = (unsigned char)temp;
        }
        matrix->data[r] = row;
    }
}

void print_matrix(struct Matrix matrix) {
    printf("Input matrix:\n");
    for (int r = 0; r < matrix.row; r++) {
        for (int c = 0; c < matrix.column; c++) {
            printf("%u ", matrix.data[r][c]);
        }
        printf("\n");
    }
}

void free_matrix(struct Matrix matrix) {
    for (int r = 0; r < matrix.row; r++) {
        free(matrix.data[r]);
    }
    free(matrix.data);
}

unsigned pow_mod(unsigned n, unsigned k, unsigned m) {
    printf("\tpow for %d and %d\n", n, k);
    unsigned mult = n % m;
    unsigned prod = 1;
    while (k > 0) {
        printf("\t%d\n", mult);
        if ((k % 2) == 1) {
            prod = (prod * mult) % m;
            k = k - 1;
        }
        mult = (mult * mult) % m;
        k = k / 2;
    }
    return prod;
}

void powNxN(unsigned (*n)[N], unsigned x) {
	for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
			n[i][j] = pow_mod(n[i][j], x, UINT_MAX);
		}
	}
}

int main() {
    struct Matrix matrix;
    init_from_stdin(&matrix);

    print_matrix(matrix);

        unsigned tmp[N][N];
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                tmp[i][j] = matrix.data[i][j];
            }
        }

        // Работаем через powNxN
        powNxN(tmp, 2);

        // Копируем результат обратно в matrix.data
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                matrix.data[i][j] = tmp[i][j];
            }
        }

	print_matrix(matrix);
    free_matrix(matrix);
    return 0;
}
