#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int int_to_bit_string(int n, int start_pos, int write_size, char* array) {
	int end_pos = start_pos + write_size;
	
	if (start_pos == 0) { // заполняем c начала
		if(n < 2) {
			array[0] = n;
        		return 1;
		}
		int m = 1;
		for (;m*2 < n; m*=2) {}

		for(int i = start_pos; m > 0; i++) {
			array[i] = n / m;
			assert(array[i] == 0 || array[i] == 1);
			if (array[i] > 0) n = n - m;
			m = m / 2;
		}

    	} else {
		int m = pow(2, write_size - 1);
		for(int i = start_pos; i < end_pos; i++) {
			array[i] = n / m;
			assert(array[i] == 0 || array[i] == 1);
			if (array[i] > 0) n = n - m;
			m = m / 2;
		}
	}
	return end_pos;
}

int main() {
    	int x, y, res;
    	res = scanf("%d%d", &x, &y);
	if (res != 2) {
        	printf("%s\n", "Wrong input");
        	abort();
	}
	
	char bit_string[8] = {0};
	int used_bits = 0;
	used_bits += int_to_bit_string(x, used_bits, 2, bit_string);
	used_bits += int_to_bit_string(y, used_bits, 2, bit_string);

	for(int i = 0; i < 8; i++) printf("%d", bit_string[i]);
	return 0;
}
