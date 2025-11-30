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

struct node {
	struct node *parent;
	struct node *left;
	struct node *right;
	unsigned char data;
};

void push(struct node **top, unsigned char value){
	if (top == NULL || (*top) == NULL) {
		(*top) = calloc(1, sizeof(struct node));
		(*top)->data = value;
		return;
	}
	if (value < (*top)->data) push(&(*top)->left, value);
	else if (value > (*top)->data) push(&(*top)->right, value);
	else return;
}

void pre_order(struct node *tree) {
	if (tree == NULL) return;
	printf("%d ", tree->data);
	pre_order(tree->left);
	pre_order(tree->right);
}

void post_order(struct node *tree) {
	if (tree == NULL) return;
	post_order(tree->left);
	post_order(tree->right);
	free(tree);
}

struct node *init_tree(unsigned char *p, int size) {
	struct node *top = NULL;
	for (int i = 0; i < size; i++) {
        push(&top, p[i]);
	}
	return top;
}

int main() {
	int size = 5;
	unsigned char *p = safe_malloc(size);

	size = init_from_stdin(&p, size);
    print(p, size);

	// Write your code here!
	struct node *top = init_tree(p, size);

	pre_order(top);
	post_order(top);
    free(p);
    return 0;
}
