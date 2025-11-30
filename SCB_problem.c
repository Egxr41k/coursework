#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

unsigned char *safe_malloc(int size) {
    unsigned char *p = malloc(size * sizeof(unsigned char));
    if (!p) {
        printf("Memory not allocated\n");
        abort();
	}
	return p;
}

void safe_copy(unsigned char *old_array,
	       		int old_size,
	       		unsigned char *new_array) {
	for (int i = 0; i < old_size; i++) {
        new_array[i] = old_array[i];
	}
}

void set_size(unsigned char **p, int old_size, int new_size) {
	unsigned char *new_array = safe_malloc(new_size);
	safe_copy(*p, old_size, new_array);
	free(*p);
	*p = new_array;
}

int init_from_stdin(unsigned char **p, int size) {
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

		unsigned temp;
        	if (scanf("%u", &temp) != 1) {
			size = i;
			set_size(p, size, size);
			break;
		}
        	(*p)[i] = (unsigned char) temp;
    }
	printf("\n");

	printf("Allocated size: %d\n", size);

	return size;
}

void print(unsigned char *p, int size) {
	for (int i = 0; i < size; i++) {
        	printf("%u ", p[i]);
	}
   	printf("\n");
}

typedef int (*cmp_t)(void const *lhs, void const *rhs);

void* cbsearch(void const * key, void const * base, int num, int size, cmp_t cmp){
	int l = 0;
	int r = num - 1;
	while (l <= r) {
		int m = l + (r - l) / 2;
		int res = cmp((char *)base + m * size, key);
		
		if (res == 0) return (char *)base + m * size;
		if (res > 0) l = m + size;
		if (res < 0) r = m - size;
	}
	return (char *)base + num;
}

int unsigned_less(void const *lhs, void const *rhs) {
	unsigned const * lhsu = (unsigned const *) lhs;
	unsigned const * rhsu = (unsigned const *) rhs;
	if (*lhsu == *rhsu) return 0;
	if (*lhsu > *rhsu) return -1;
	if (*lhsu < *rhsu) return 1;
}

int main() {
	int size = 5;
	unsigned char *p = safe_malloc(size);

	size = init_from_stdin(&p, size);
    print(p, size);

	// Write your code here!
	cmp_t unsigned_cmp = &unsigned_less;
	
	int index = 1;
	
	unsigned char *result = cbsearch(
		(void *)(p + index),
		(void *)p,
		size,
		1,
		unsigned_cmp);

	printf("Index: %d\n", p[index]);
	printf("Result: %d\n", *result);
	
	assert(p + index == result);
	
    free(p);
    return 0;
}
