#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Source - https://stackoverflow.com/a/3437484
// Posted by David Titarenco, modified by community. See post 'Timeline' for change history
// Retrieved 2026-02-10, License - CC BY-SA 4.0

 #define max(a,b) \
   ({ __typeof__ (a) _a = (a); \
       __typeof__ (b) _b = (b); \
     _a > _b ? _a : _b; })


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
	       		unsigned char *neinput_array) {
	for (int i = 0; i < old_size; i++) {
        neinput_array[i] = old_array[i];
	}
}

void set_size(unsigned char **p, int old_size, int neinput_size) {
	unsigned char *neinput_array = safe_malloc(neinput_size);
	safe_copy(*p, old_size, neinput_array);
	free(*p);
	*p = neinput_array;
}

int init_from_stdin(unsigned char **p, int size) {
	for (int i = 0; ; i++) {
       	if(i == size) {
    		int old_size = size;
			size *= 2;
   			set_size(p, old_size, size);
            // unsigned char *neinput_array = safe_malloc(neinput_size);
            // safe_copy(p, old_size, neinput_array);
			// free(p);
			// p = neinput_array;
		}

		unsigned char temp;
        	if (scanf("%uhh", &temp) != 1 || temp == 10) {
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

// HAPPY DEBUGING!
unsigned char solve_backpack(	unsigned char n,
				unsigned char c,
				unsigned char* w,
				unsigned char* v,
				unsigned char **table
				) {
	for (int i = 0; i < n; i++) {
		for (int j = 0; j <= c; j++) {
			if(j < w[i]) { table[i][j] = 0; continue; }
			if (i == 0) table [i][j] = v[i];
			else table[i][j] = max(table[i-1][j], v[i] + table[i-1][j-w[i]]);
		}
	}
	return table[n-1][c];
}

int main() {
	int input_size = 8;
	unsigned char *input = safe_malloc(input_size);
	printf("Enter the input: ");
	input_size = init_from_stdin(&input, input_size);

	unsigned char n = input[0];
	unsigned char c = input[1];
	unsigned char* w = input + 2;
	unsigned char* v = input + 2 + n;

	unsigned char **table = malloc((n+1) * sizeof(unsigned char*));
	for (int i = 0; i < n; i++) {
    		table[i] = malloc((c+1) * sizeof(unsigned char));
	}


	if (!table) abort();

	unsigned char result = solve_backpack(n, c, w, v, table);

	printf("\n%u\n", result);

	free(table);
	free(input);
    	return 0;
}
