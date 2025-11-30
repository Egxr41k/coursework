#include <stdio.h>

struct node {
	struct node *parent;
	struct node *left;
	struct node *right;
	int *data;
};

void pre_order(struct node *tree) {
	if (tree == NULL) return;
	printf("%d ", *tree->data);
	pre_order(tree->left);
	pre_order(tree->right);
}
