#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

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

#define MAX_MATCHES 10

unsigned char* substring_reverse(unsigned char* pattern, unsigned char* text) {
	regex_t regex;
	int res;
	char BUFFER[128];
	regmatch_t matches [MAX_MATCHES];

	res = regcomp (&regex, pattern, REG_EXTENDED);
	if (res) {
		regerror(res, &regex, BUFFER, sizeof(BUFFER));
		fprintf(stderr, "Regex match failed: %s\n", BUFFER);
		exit(EXIT_FAILURE);
	}

	printf("Nsubs = %zu\n", regex.re_nsub);
	res = regexec(&regex, text, MAX_MATCHES, matches, 0);
	if (!res) {
		for (size_t i = 0; i <= regex.re_nsub; i++ ) {
			char buff[20] = "";
			printf("szso[%zu]=%11d\n", i, matches[i].rm_so);
			printf("szeo[%zu]=%11d\n", i, matches[i].rm_eo);
			memcpy(buff, text + matches[i].rm_so, matches[i].rm_eo);
			printf("group[%zu]: [%s]\n", i, buff);

			int match_length = matches[i].rm_eo - matches[i].rm_so;
			buff[match_length] = '\0';
			char* start = strstr(text, buff);
			for (int i = 0; i < match_length; i++) {
				start[i] = buff[match_length - 1 - i];
			}			
		}		
	}
	return text;
}

int main() {
	int pattern_size = 8;
	unsigned char *pattern = safe_malloc(pattern_size);
	printf("Enter the pattern: ");
	pattern_size = init_from_stdin(&pattern, pattern_size);


	int text_size = 8;
	unsigned char *text = safe_malloc(text_size);
	printf("Enter the text: ");
	text_size = init_from_stdin(&text, text_size);
	// Write your code here!
	
	unsigned char* result = substring_reverse(pattern, text);
	if (result) {
		printf("%s\n", text);
	}

	free(pattern);
	free(text);
    	return 0;
}
