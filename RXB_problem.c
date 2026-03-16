#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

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
			size = i + 1;
			set_size(p, old_size, size);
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

void validate_email(char* email) {
	const char *cregex = "[а-яА-ЯёЁA-Za-z0-9]@[[:lower:]].[[:lower:]]";

	int res;
	regex_t regex;
	regcomp(&regex, cregex, 0);
	res = regexec(&regex, email, 0, NULL, 0);
	if (res == 0)
		puts("Match");
	if (res == REG_NOMATCH)
		puts("No match");
	regfree(&regex);
}

int main() {
	int email_size = 8;
	char *email = safe_malloc(email_size);
	printf("Enter the email: ");
	email_size = init_from_stdin(&email, email_size);
	
	validate_email(email);

	free(email);
    	return 0;
}
