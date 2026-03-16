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

char *replace(const char *str, const char *from, const char *to) {
    if (!str || !from || !to) return NULL;

    size_t from_len = strlen(from);
    size_t to_len   = strlen(to);

    if (from_len == 0) return NULL; // защита от бесконечного цикла

    // 1. считаем количество вхождений
    size_t count = 0;
    const char *p = str;

    while ((p = strstr(p, from))) {
        count++;
        p += from_len;
    }

    // 2. выделяем новую строку
    size_t new_len = strlen(str) + count * (to_len - from_len);
    char *result = malloc(new_len + 1);
    if (!result) return NULL;

    // 3. основной проход
    const char *src = str;
    char *dst = result;

    while ((p = strstr(src, from))) {
        size_t n = p - src;
        memcpy(dst, src, n);
        dst += n;

        memcpy(dst, to, to_len);
        dst += to_len;

        src = p + from_len;
    }

    // хвост
    strcpy(dst, src);

    return result;
}


int main() {
	int word_size = 8;
	unsigned char *word = safe_malloc(word_size);
	printf("Enter the word: ");
	word_size = init_from_stdin(&word, word_size);


	int text_size = 8;
	unsigned char *text = safe_malloc(text_size);
	printf("Enter the text: ");
	text_size = init_from_stdin(&text, text_size);
	// Write your code here!

	char *s = (char *) malloc(41);
	strcpy(s, "Hello, %username, how are you, %username");
	char *r = replace(s, "%username", "Eric, the Blood Axe");

	free(word);
	free(text);
    	return 0;
}
