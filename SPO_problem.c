#include <stdio.h>
#include <stdlib.h>

struct node {
	struct node *parent;
	struct node *left;
	struct node *right;
	int data;
};

struct stacknode {struct stacknode *next; struct node *data; };

void push(struct stacknode **stack, struct node* data) {
	struct stacknode *tmp = calloc(1, sizeof(struct stacknode));
	tmp->data = data;
	tmp->next = *stack;
}

struct node *pop(struct stacknode **stack) {
	struct node *data = (*stack)->data;
	struct stacknode *tmp = (*stack)->next;
	free(*stack);
	*stack = tmp;
	return data;
}

void iterative_preorder(struct node* root) {
	struct stacknode* s = NULL;
	push(&s, root);

	while (s->next != NULL) {
		struct node *tree_node = pop(&s);
		printf("%d ", tree_node->data);
		push(&s, tree_node->right);
		push(&s, tree_node->left);
	}
}
