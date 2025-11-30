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

void swap(unsigned char *v1, unsigned char *v2) {
	unsigned char tmp = *v1;
	*v1 = *v2;
	*v2 = tmp;
}

unsigned partition(unsigned char *arr, int low, int high) {
	int pi = low;
	low++;

	while(low < high) {
		if(arr[low] < arr[pi]) {
		    low++;
			continue;
		}
		if (arr[high] > arr[pi]) {
			high--;
			continue;
		}
		swap(arr + low, arr + high);
		low++;
		high--;
	}
	swap(arr + pi, arr + low - 1);
	return low - 1;
} 

void qsort_impl(unsigned char *arr, int low, int high) {
	if (low >= high) return;
	
	unsigned pi = partition(arr, low, high);
	if(pi > low) qsort_impl(arr, low, pi);
	qsort_impl(arr, pi + 1, high);
}

void myqsort(unsigned char *arr, int len) {
	qsort_impl(arr, 0u, len - 1);
}

int main() {
	int size = 5;
	unsigned char *p = safe_malloc(size);

	size = init_from_stdin(&p, size);
    print(p, size);

	// Write your code here!
	myqsort(p, size);	
	// partition(p, 0, size - 1);
	
	print(p, size);
    free(p);
    return 0;
}
