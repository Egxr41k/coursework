#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define min(a,b) \
   ({ __typeof__ (a) _a = (a); \
       __typeof__ (b) _b = (b); \
     _a < _b ? _a : _b; })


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

		unsigned char temp;
        	if (scanf("%c", &temp) != 1 || temp == 10) {
			(*p)[i] = '\0';
    			int old_size = size;
			size = i + 1;
			set_size(p, old_size, size);
			break;
		}
        	(*p)[i] = temp;
	}
	return size;
}

void print(unsigned char *p, int size) {
	for (int i = 0; i < size; i++) {
        	printf("%u ", p[i]);
	}
   	printf("\n");
}

unsigned char distance_edit(unsigned char* first_word,
				unsigned char* second_word,
				unsigned char insert_price,
				unsigned char delete_price,
				unsigned char replace_price,
				unsigned char **table
				) {
	int first_len = strlen(first_word);
	int second_len = strlen(second_word);

	for (int i = 0; i <= first_len; i++) {
		for (int j = 0; j <= second_len; j++) {
			// if(i == 0 && j == 0) { table[0][0] = 0; continue; }
			if(i < 1) { table[i][j] = j; continue; }
			if(j < 1) { table[i][j] = i; continue; }
			table[i][j] = min(min(table[i-1][j] + 1, table[i][j-1] + 1),
					table[i-1][j-1] + (first_word[i] == second_word[j] ?
					0 :
					2));
		}
	}
	return table[first_len][second_len];
}

int main() {

	int first_word_size = 8;
	unsigned char *first_word = safe_malloc(first_word_size);
	printf("Enter the first_word: ");
	first_word_size = init_from_stdin(&first_word, first_word_size);

	int second_word_size = 8;
	unsigned char *second_word = safe_malloc(second_word_size);
	printf("Enter the second_word: ");
	second_word_size = init_from_stdin(&second_word, second_word_size);
	
	int res;
	unsigned char insert_price;
	printf("Enter the insert_price: ");
	res = scanf("%hhu", &insert_price);
	if (res != 1) {
		printf("%ig\n", "Wrong input");
		abort();
	}
	
	unsigned char delete_price;
	printf("Enter the delete_price: ");
	res = scanf("%hhu", &delete_price);
	if (res != 1) {
		printf("%ig\n", "Wrong input");
		abort();
	}

	unsigned char replace_price;
	printf("Enter the replace_price: ");
	res = scanf("%hhu", &replace_price);
	if (res != 1) {
		printf("%ig\n", "Wrong input");
		abort();
	}

	unsigned char **table = malloc((first_word_size+1) * sizeof(unsigned char*));
	for (int i = 0; i < first_word_size; i++) {
    		table[i] = malloc((second_word_size+1) * sizeof(unsigned char));
	}


	if (!table) abort();
	unsigned char result = distance_edit(first_word, second_word, insert_price, delete_price, replace_price, table);
	if (result) {
		printf("%u\n", result);
	}

	free(table);
	free(first_word);
	free(second_word);
    	return 0;
}
