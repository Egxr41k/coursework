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

int majority_element(unsigned char const *p, int size) {
    unsigned char max;
    for (int i = 0; i < size; i++) {
        if (p[i] > max) max = p[i];
    }

	unsigned char *temp = calloc(max + 1, sizeof(unsigned char));
	
    for (int i = 0; i < size; i++) {
    	temp[p[i]] += 1;
	}
	
	int result = -1;	
	for (int i = 0; i < size; i++) {
    	if(temp[i] > size / 2) result = i;
	}
	free(temp);
	return result; 
}

int main() {
	int size = 5;
	unsigned char *p = safe_malloc(size);

	size = init_from_stdin(&p, size);
    print(p, size);

	// Write your code here!
	int res = majority_element(p, size);
	printf("majority is %d", res);
    free(p);
    return 0;
}
