#include <stdio.h>
#include <stdlib.h>

char *safe_malloc(int size) {
    char *p = malloc(size * sizeof(char));
    if (!p) {
        printf("Memory not allocated\n");
        abort();
	}
	return p;
}

void safe_copy(char *old_array,
	       		int new_size,
	       		char *new_array) {
	for (int i = 0; i < new_size; i++) {
        new_array[i] = old_array[i];
	}
}

void set_size(char **p, int old_size, int new_size) {
	char *new_array = safe_malloc(new_size);
	safe_copy(*p, new_size, new_array);
	free(*p);
	*p = new_array;
}

int init_from_stdin(char **p, int size) {
	for (int i = 0; ; i++) {
       	if(i == size) {
    		int old_size = size;
			size *= 2;
   			set_size(p, old_size, size);
            // char *new_array = safe_malloc(new_size);
            // safe_copy(p, old_size, new_array);
			// free(p);
			// p = new_array;
		}

		char temp;
        	if (scanf("%c", &temp) != 1 || temp == 10) {
			(*p)[i] = '\0';
            int old_size = size;
            printf("Old allocated size: %d\n", old_size);
			size = i + 1;
			set_size(p, old_size, size);
			printf("Allocated size: %d\n", size);
			break;
		}
        	(*p)[i] = temp;
	}
	return size;
}

void print(char *p, int size) {
	for (int i = 0; i < size; i++) {
        	printf("%u ", p[i]);
	}
   	printf("\n");
}


int main() {
	int text_size = 8;
	char *text = safe_malloc(text_size);
	printf("Enter the text: ");
	text_size = init_from_stdin(&text, text_size);
	// Write your code here!


	free(text);
    return 0;
}
