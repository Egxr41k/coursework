#include <stdio.h>
#include <stdlib.h>

struct node_t {struct node_t *next; int contents; };

void append(struct node_t *top, int value){
	if (top->next == NULL) {
		top->next = calloc(1, sizeof(struct node_t));
		top->next->contents = value;
		top->next->next = NULL;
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

// * -> * -> *
// ^    ^    ^ 

struct node_t *reverse(struct node_t *top) {
	if (top == NULL) return;
	if (top->next == NULL) return top;
	
	struct node_t *fst = top;
	struct node_t *snd = top->next;

	while (snd->next != NULL) {
		struct node_t *tmp = snd->next;
		snd.next -> fst;
		fst = snd;
		snd = tmp;
	}

	top.next = NULL
	return fst;

}

void print_list(struct node_t *top) {
	printf("%d ", top->contents);
	if (top->next == NULL) return;
	print_list(top->next);
}

FILE *safe_rfopen(const char *name) {
	FILE *f;
	f = fopen(name, "r");
	if (f == NULL) {
		perror("Error opening file");
		abort();
	}
	return f;
}

struct node_t *read_list(FILE *inp) {
	struct node_t *even_top = calloc(1, sizeof(struct node_t));
	// even_top->next = calloc(1, sizeof(struct node_t));
	struct node_t *odd_top = calloc(1, sizeof(struct node_t));
	// odd_top->next = calloc(1, sizeof(struct node_t));

	for (;;) {
		int n;
		int ret;
		ret = fscanf(inp, "%d", &n);
		if (ret == EOF) break;
		if (ret != 1) { fclose(inp); abort(); }

		if (n % 2 == 0) append(even_top, n);
	 	else append(odd_top, n);
	}

	if (even_top->next == NULL){
		free(even_top);
		return odd_top;
	}

	if (odd_top->next == NULL){
		free(odd_top);
		return even_top;
	}

	concat(even_top, odd_top);
	free(odd_top);
	return even_top;
}

int main(int argc, char **argv) {
	// check arguments count
	if(argc != 2) {
		printf("Usage: %s <file>\n", argv[0]);
		return 1;
	}

	FILE *f = safe_rfopen(argv[1]);
	struct node_t *top = read_list(f);
	fclose(f);

	print_list(top->next);

	delete_list(top);
	//free(top);
	printf("\n");
}
