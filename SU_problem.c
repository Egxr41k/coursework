#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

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

char* strstrci(char const* haystack, char const* needle) {
	int i = 0;
	char* result = malloc(strlen(haystack) * sizeof(char));
	strcpy(result, haystack);
	for (;i < strlen(haystack);i++) {
		for (int j = 0; j < strlen(needle); j++) {
			if (tolower(haystack[i+j]) != tolower(needle[j])) break;
			if (j == strlen(needle) - 1) return result + i;
		}
	}
	return NULL;
}

int main() {
	// int needle_size = 8;
	// unsigned char *needle = safe_malloc(needle_size);
	// printf("Enter the needle: ");
	// needle_size = init_from_stdin(&needle, needle_size);


	// int haystack_size = 8;
	// unsigned char *haystack = safe_malloc(haystack_size);
	// printf("Enter the haystack: ");
	// haystack_size = init_from_stdin(&haystack, haystack_size);
	// Write your code here!
	
	// unsigned char* result = strstrci(needle, haystack);
	// if (result) {
	//	printf("%s\n", haystack);
	// }
	
	char const *needle = "Ab", *src = "abracadaBra";
	char *pos1, *pos2, *pos3;
	pos1 = strstrci (src, needle);      assert(pos1 != NULL);
	pos2 = strstrci (pos1+ 2, needle);  assert (pos2 != NULL); 
	pos3 = strstrci (pos2 + 2, needle); assert(pos3 == NULL);

	// free(needle);
	// free(src);
	free(pos1);
    	return 0;
}
