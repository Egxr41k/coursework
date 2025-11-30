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

unsigned moveright(unsigned char *arr, int from, int to) {
	for (int i = (to - from); i >= 0; i--) {
		arr[(from + i)] = arr[(from + i) - 1];
	}
}

void merge(unsigned char *arr, int l, int m, int r) {
	int il = l, ir = m + 1;
	for(; il <= m && ir <= r;) {
		if (arr[ir] < arr[il]) {
			int tmp = arr[ir];
			moveright(arr, il, ir);
			arr[il] = tmp;
			ir++;
		} else il++;
	}
}

void merge_sort_imp(unsigned char *arr, int l, int r) {
	if (l >= r) return;
	int m = (l + r) / 2;
	merge_sort_imp(arr, l, m);
	merge_sort_imp(arr, m + 1, r);
	merge(arr, l, m, r);
}

int main() {
	int size = 5;
	unsigned char *p = safe_malloc(size);

	size = init_from_stdin(&p, size);
    print(p, size);

	// Write your code here!
	
	merge_sort_imp(p, 0, size-1);
    print(p, size);

    free(p);
    return 0;
}
