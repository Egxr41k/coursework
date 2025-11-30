#include <stdlib.h>
#include <limits.h>

struct node {
	struct node *parent;
	struct node *left;
	struct node *right;
	int *data;
};

int pre_order(struct node *tree, int left, int right) {
	if (tree == NULL) return 1;
	if (!(left > *tree->data || *tree->data < right)) return 0;
	return !(pre_order(tree->left, left, *tree->data) ||
			pre_order(tree->right, *tree->data, right));
}

int is_search(struct node *tree) {
	return pre_order(tree, INT_MIN, INT_MAX);
}
