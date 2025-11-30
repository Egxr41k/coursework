#include <stdio.h>
#include <stdlib.h>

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

void swap(void *v1, void *v2, int eltsize) {
    unsigned char tmp;
    unsigned char *p1 = v1;
    unsigned char *p2 = v2;
    for (int i = 0; i < eltsize; i++) {
        tmp = p1[i];
        p1[i] = p2[i];
        p2[i] = tmp;
    }
}

typedef int (*cmp_t)(void const *key, void const *elt);

int selstep(void *arr, int eltsize, int numelts, int nsorted, cmp_t cmp){
	if (numelts - 1 <= nsorted) return 0;
	int min_index = nsorted;
    for (int j = min_index + 1; j < numelts; j++) {
        void *pj = (char *)arr + j * eltsize;
       	void *pmin = (char *)arr + min_index * eltsize;
        
		if (cmp(pj, pmin) < 0) {
           	min_index = j;
       	}
	 }
     if (min_index != nsorted) {
		void *p1 = (char *)arr + nsorted * eltsize;
        void *p2 = (char *)arr + min_index * eltsize;
        swap(p1, p2, eltsize);
	}
	return 1;
}

int unsigned_less(void const *lhs, void const *rhs) {
	unsigned char const * lhsu = (unsigned char const *) lhs;
	unsigned char const * rhsu = (unsigned char const *) rhs;
	if (*lhsu == *rhsu) return 0;
	if (*lhsu < *rhsu) return -1;
	if (*lhsu > *rhsu) return 1;
}

int main() {
	int size = 5;
	unsigned char *p = safe_malloc(size);

	size = init_from_stdin(&p, size);
    print(p, size);

	// Write your code here!
	cmp_t unsigned_cmp = &unsigned_less;
	
	for (int i = 0; i < size; i++) {
        selstep((void *)p, sizeof(unsigned char), size, i, unsigned_less);
		print(p, size);
	}
    free(p);
    return 0;
}
