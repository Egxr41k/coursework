#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <math.h>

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

int int_to_bit_string(int n, int start_pos, int write_size, char* array) {
	int end_pos = start_pos + write_size;

	if (start_pos == 0) { // заполняем c начала
		if(n < 2) {
			array[0] = n;
        		return 1;
		}
		int m = 1;
		for (;m*2 <= n; m*=2) {}

		int i;
		for(i = start_pos; m > 0; i++) {
			array[i] = n / m;
			assert(array[i] == 0 || array[i] == 1);
			if (array[i] > 0) n = n - m;
			m = m / 2;
		}
		return i;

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

int bit_string_to_int(const char *s, int len) {
    int res = 0;

    for (int i = 0; i < len; i++) {
        // Сдвигаем результат влево
        res <<= 1;

        // Просто берем значение байта (0 или 1) и добавляем в младший бит
        // Теперь мы не сравниваем с '1', а работаем с самим значением
        if (s[i] & 1) {
            res |= 1;
        }
    }
    return res;
}

int main(int argc, char **argv) {
    // check arguments count
	if(argc != 2) {
		printf("Usage: %s <file>\n", argv[0]);
		return 1;
	}

	FILE *file;
	char line[256];

	file = fopen(argv[1], "r");
	if (file == NULL) {
		perror("Error opening file");
		abort();
	}

	char max_opcode = 49;
	char **mnemonics = calloc(max_opcode + 1, sizeof(char*));

	mnemonics[0]  = "MOVI";
	mnemonics[8]  = "ADD";
	mnemonics[9]  = "SUB";
	mnemonics[10] = "MUL";
	mnemonics[11] = "DIV";
	mnemonics[48] = "IN";
	mnemonics[49] = "OUT";

	int dest[256];
	int result;
	for(int i = 0; fgets(line, 255, file) != NULL; i++) {
		printf("line %d: %s", i, line);
		// 2. побить по пробелам
		int words_count = 0;
		char** words = str_split(line, ' ', &words_count);
		char bit_string[8];
		for (int j = 0; j <= max_opcode; j++) {
			if((mnemonics[j] == 0) || (strstr(words[0],  mnemonics[j]) != words[0])) { continue; }

			// перевод мнемоники
            int used_bits = int_to_bit_string(j,0,0, bit_string);

			assert(~(j == 0) | (used_bits == 1));
        		assert(~(j >= 8 && j <= 11) | (words_count == 3));

        		// перевод операндов
        		int operands_count = words_count - 1;
			int reg_bit_size = (8 - used_bits) / operands_count;


			assert(~(j == 0) | (reg_bit_size == 7));
			assert(~(j != 0) | (reg_bit_size == 2));

			if (j == 0) {
				int operand = atoi(words[1]);
				used_bits = int_to_bit_string(operand, used_bits, reg_bit_size, bit_string);
			} else {
				for (int k = 0; k < operands_count; k++){
					assert(words[k + 1][0] >= 65);
					used_bits = int_to_bit_string(words[k + 1][0] - 65, used_bits, reg_bit_size, bit_string);
				}
			}
			assert(used_bits == 8);
			break;
		}

		result = bit_string_to_int(bit_string, 8);
		printf("result %d: %d\n", i, result);

		dest[i] = result;
		free(words);
	}



	fclose(file);
	free(mnemonics);
	return 0;
}
