#include <stdio.h>
#include <stdlib.h>

unsigned *safe_malloc(int size) {
    unsigned *p = malloc(size * sizeof(unsigned));
    if (!p) {
        printf("Memory not allocated\n");
        abort();
	}
	return p;
}

void safe_copy(unsigned *old_array,
	       		int old_size,
	       		unsigned *new_array) {
	for (int i = 0; i < old_size; i++) {
        new_array[i] = old_array[i];
	}
}

void set_size(unsigned **p, int old_size, int new_size) {
	unsigned *new_array = safe_malloc(new_size);
	safe_copy(*p, old_size, new_array);
	free(*p);
	*p = new_array;
}

int init_from_stdin(unsigned **p, int size) {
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
        	(*p)[i] = (unsigned) temp;
    }
	printf("\n");

	printf("Allocated size: %d\n", size);

	return size;
}

void print(unsigned *p, int size) {
	for (int i = 0; i < size; i++) {
        	printf("%u ", p[i]);
	}
   	printf("\n");
}

struct node_t {struct node_t *next; unsigned contents; };

void append(struct node_t *top, unsigned value){
	if (top->next == NULL) {
		top->next = calloc(1, sizeof(struct node_t));
		top->next->contents = value;
		top->next->next = NULL;
		return;
	}
	if (top->next->contents > value){
		struct node_t* temp = top->next;
		top->next = calloc(1, sizeof(struct node_t));
		top->next->contents = value;
		top->next->next = temp;
		return;
	}
	append(top->next, value);
}

void concat(struct node_t *first, struct node_t *second){
	if (first->next == NULL) {
		first->next = second->next;
		return;
	}
	concat(first->next, second);
}

void delete_list(struct node_t *top) {
	if (top->next == NULL) return;
	delete_list(top->next);
	free(top);
}

void print_list(struct node_t *top) {
	printf("%d ", top->contents);
	if (top->next == NULL) return;
	print_list(top->next);
}

void bucket_sort(unsigned *p, int size) {
	struct node_t **buckets = calloc(size, sizeof(struct node_t *));
	if (!buckets) {
        printf("Memory not allocated\n");
        abort();
	}

	for (int i = 0; i < size; i++) {
    	buckets[i] = calloc(1, sizeof(struct node_t));
		if (!buckets[i]) {
        	printf("Memory not allocated\n");
        	abort();
		}
    }

	unsigned max = p[0];
    for (int i = 0; i < size; i++) {
		if (p[i] > max) max = p[i];
    }

	printf("\n");
    for (int i = 0; i < size; i++) {
        // int k = p[i] / (max / size);
        int k = (p[i] * size) / (max+1);
		// printf("\nappend %d to %d bucket(%d - %d) ", p[i], k, k * (max + 1 / size), (k+1) * (max + 1 / size));
		// printf("%d / (%u / %d) = %d", p[i], max, size, k);
		append(buckets[k], p[i]);
    }

	printf("\n");
	for (int i = 0; i < size; i++) {
    	// printf("\n%d bucket:", i);
		print_list(buckets[i]);
    	delete_list(buckets[i]);
	}
	// free(buckets);
}

int main() {
	int size = 5;
	unsigned *p = safe_malloc(size);

	size = init_from_stdin(&p, size);
    print(p, size);

	// Write your code here!
	bucket_sort(p, size);
    free(p);
    return 0;
}
