#include <stdio.h>
#include <stdlib.h>

int *safe_malloc(int size) {
    int *p = malloc(size * sizeof(int));
    if (!p) {
        printf("Memory not allocated\n");
        abort();
	}
	return p;
}

void safe_copy(int *old_array,
	       		int old_size,
	       		int *new_array) {
	for (int i = 0; i < old_size; i++) {
        new_array[i] = old_array[i];
	}
}

void set_size(int **p, int old_size, int new_size) {
	int *new_array = safe_malloc(new_size);
	safe_copy(*p, old_size, new_array);
	free(*p);
	*p = new_array;
}

int init_from_stdin(int **p, int size) {
	for (int i = 0; ; i++) {
       	if(i == size) {
    		int old_size = size;
			size *= 2;
   			set_size(p, old_size, size);
            // unsigned char *new_array = safe_malloc(new_size);
            // safe_copy(p, old_size, new_array);
			// free(p);
			// p = new_array;
		}

		int temp;
        	if (scanf("%u", &temp) != 1) {
			size = i;
			set_size(p, size, size);
			break;
		}
        	(*p)[i] = temp;
    }
	printf("\n");

	printf("Allocated size: %d\n", size);

	return size;
}

void print(int *p, int size) {
	for (int i = 0; i < size; i++) {
        	printf("%u ", p[i]);
	}
   	printf("\n");
}

void print_buckets(int *a, int n, int ndigits) {
	int expn = 1;

	for(int i = 0; i <= ndigits; ++i) {
		printf("\n\ncalculating for %d digit", i);
		
		printf("\nbuckets:               ");
		int b[10] = {0};
		for (int j = 0; j < n; ++j) 
			b[(a[j] / expn) % 10] += 1;
		
		for (int j = 0; j < 10; ++j)
			printf("%d ", b[j]);
		
		printf("\ninclusive scan result: ");
		
		// b[0] = 0;
		for(int j = 1; j < 10; ++j)
			b[j] += b[j - 1];
		
		for (int j = 0; j < 10; ++j)
			printf("%d ", b[j]);
		
		printf("\nswapping result:       ");
		
		int temp[n];
		for (int j = 0; j < n; ++j){
			temp[j] = a[j];
		}

		for (int j = n - 1; j >= 0; j--) {
			// int *bucket_value = b + (a[j] / expn) % 10;
			temp[b[(a[j] / expn) % 10] - 1] = a[j];
			b[(a[j] / expn) % 10] -= 1;
		}
		
		for (int j = 0; j < n; ++j){
			a[j] = temp[j];
			printf("%d ", a[j]);
		}
		expn *= 10;
	}
}

int main() {
	int size;
	int ndigits;
	int res;
	
	res = scanf("%u", &size);
    if (res != 1) {
        printf("%s\n", "Wrong size input");
        abort();
    }

	int *p = safe_malloc(size);

	size = init_from_stdin(&p, size);
    print(p, size);
#if 0
	int ndres = scanf("%u", &ndigits);
    if (ndres != 1) {
        printf("%s\n", "Wrong ndigits input");
        abort();
    }
#endif
	// 1. crashing when ndigits > 0
	// 2. broken ndigits input
    print_buckets(p, size, 2);
	
	free(p);
    return 0;
}
