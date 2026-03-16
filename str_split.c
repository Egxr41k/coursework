#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

char** str_split(char* str, char split, int* dest_size) {
	int len = strlen(str);
	char** substrings = malloc(len * sizeof(char *));
	int count = 0;
	char buffer[16];
	int bi = 0;
	for (int i = 0; i < len; i++) {

		if(str[i] == split) {		
			buffer[bi] = '\0';
			
			substrings[count] = malloc((bi +1)* sizeof(char));
			strcpy(substrings[count++], buffer);
			bi = 0;
			continue;
		}
		buffer[bi] = str[i];
		bi++;

	}
		
	buffer[bi] = '\0';
	substrings[count] = malloc((bi +1)* sizeof(char));
	strcpy(substrings[count++], buffer);
	
	char **temp = realloc(substrings, count * sizeof(char *));
	if (temp == NULL) {
		perror("memory not allocated");
	 	abort();
	}

	substrings = temp;

	*dest_size = count;
	return substrings;
}

int main() {
	int text_size = 8;
	char *text = safe_malloc(text_size);
	printf("Enter the text: ");
	text_size = init_from_stdin(&text, text_size);
	// Write your code here!
	
	int words_count = 0;
	char** words = str_split(text, ' ', &words_count);

	for (int i = 0; i < words_count; i++) {
		printf("%s\n", words[i]);
		free(words[i]);
	}
	printf("words_count: %d\n", words_count);
	
	free(words);
	free(text);
	return 0;
}
