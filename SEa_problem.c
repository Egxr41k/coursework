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

unsigned linear_search(unsigned char const *parr, 
						unsigned len, 
						unsigned char elem) {
	unsigned i;

	for (int i = 0; i < len; ++i)
		if (parr[i] == elem)
			return i;
	
	return len;
}

void swap(unsigned char *v1, unsigned char *v2) {
	unsigned char tmp = *v1;
	*v1 = *v2;
	*v2 = tmp;
}

void selsort(unsigned char *arr, unsigned char len) {
	int min_index;
	for (int i = 0; i < len; i++) {
		int j = (i > 0) ? arr[i-1] : 0;
		for (;; j++) {
			unsigned char is_exist = linear_search(arr + i, len - i, j);
			if (is_exist != len - i) {
				min_index = is_exist + i;
				break;
			}
		}
		swap(arr + i, arr + min_index);
	}
}

int main() {
	int size = 5;
	unsigned char *p = safe_malloc(size);

	size = init_from_stdin(&p, size);
    print(p, size);

	// Write your code here!
	selsort(p, size);

	print(p, size);
    free(p);
    return 0;
}
