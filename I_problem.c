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

unsigned moveright(unsigned char *arr, unsigned char key, unsigned last) {
	for (int i = 0; i < last; i++) {
		if (key < arr[i]) {
			for (int j = last; j > i; j--) {
				arr[j] = arr[j-1];
			}
			return i;
		}
	}
}

unsigned moveright_bin(unsigned char *arr, unsigned char key, unsigned last) {
	if (last == 0) return 0;
	if (last == 1) {
		if(arr[0] > key) {
			arr[1] = arr[0];
			return 0;
		}
		return 1; 
	}
	for(int i = last / 2;;) {
		printf("\t triyng for %d: %u  %u\n", i, arr[i], key);
		if (arr[i-1] < key && key <= arr[i]) {
			for (int j = last; j > i; j--) {
				arr[j] = arr[j-1];
			}
			return i;
		}
		if (arr[i] == key) { 
			i--; 
			continue; 
		}
		if (arr[i] < key) { i = ((i + 1) / 2) + i; }
		if (arr[i] > key) { i = i / 2 ;}
	}
}

void inssort(unsigned char *arr, unsigned char len) {
	for(unsigned i = 0; i < len; i++) {
		int key = arr[i];
		unsigned pos = moveright_bin(arr, key, i);
		arr[pos] = key;
		print(arr, len);
	}
}

int main() {
	int size = 5;
	unsigned char *p = safe_malloc(size);

	size = init_from_stdin(&p, size);
    print(p, size);

	// Write your code here!
	inssort(p, size);

	print(p, size);

    free(p);
    return 0;
}
