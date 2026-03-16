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
	       		unsigned char *necoins_array) {
	for (int i = 0; i < old_size; i++) {
        necoins_array[i] = old_array[i];
	}
}

void set_size(unsigned char **p, int old_size, int necoins_size) {
	unsigned char *necoins_array = safe_malloc(necoins_size);
	safe_copy(*p, old_size, necoins_array);
	free(*p);
	*p = necoins_array;
}

int init_from_stdin(unsigned char **p, int size) {
	for (int i = 0; ; i++) {
       	if(i == size) {
    		int old_size = size;
			size *= 2;
   			set_size(p, old_size, size);
            // unsigned char *necoins_array = safe_malloc(necoins_size);
            // safe_copy(p, old_size, necoins_array);
			// free(p);
			// p = necoins_array;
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
				unsigned char* c,
				int c_size,
				unsigned char *table
				) {
	for (int i = 1; i <= n; i++) {
		int min = table[i-1];
		for (int j = 1; j < c_size; j++) {
			if(i == c[j]) { min = 0; break; }
			if(table[i - c[j]] < min) { min = table[i-c[j]]; }
		}
		table[i] = min + 1;
	}
	return table[n];
}

int main() {
	int res;
	unsigned char n;
	printf("Enter the n: ");
	res = scanf("%hhu", &n);
	if (res != 1) {
		printf("%ig\n", "Wrong input");
		abort();
	}
	
	int coins_size = 8;
	unsigned char *coins = safe_malloc(coins_size);
	printf("Enter the coins: ");
	coins_size = init_from_stdin(&coins, coins_size);

	unsigned char *table = malloc((n+1) * sizeof(unsigned char));


	if (!table) abort();

	unsigned char result = solve_backpack(n, coins, coins_size-1, table);

	printf("\n%u\n", result);

	free(table);
	free(coins);
    	return 0;
}
