#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

unsigned char* strcat_r(unsigned char* dest, int bufsz, unsigned char* src) {
	int dlength = strlen(dest); 
	int slength = strlen(src);
	int total_length = dlength + slength;

	if (total_length >= bufsz) {
		unsigned char *temp = realloc(dest, total_length * sizeof(unsigned char));	
		if (temp == NULL) return NULL;
    		dest = temp; // Успешно, обновляем указатель
	}
	
	for (int i = 0; i < slength; i++) {
		dest[i+ dlength] = src[i];
	}
	return dest;
}

int main() {
	int dest_size = 8;
	unsigned char *dest = safe_malloc(dest_size);
	printf("Enter the dest: ");
	dest_size = init_from_stdin(&dest, dest_size);


	int src_size = 8;
	unsigned char *src = safe_malloc(src_size);
	printf("Enter the src: ");
	src_size = init_from_stdin(&src, src_size);
	// Write your code here!
	
	unsigned char* result = strcat_r(dest, dest_size, src);
	if (result) {
		printf("%s\n", result);
	}

	free(dest);
	free(src);
    	return 0;
}
