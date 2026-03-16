#include <math.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* reverse:  переворачиваем строку s на месте */
void reverse(char s[])
{
    int i, j;
    char c;

    for (i = 0, j = strlen(s)-1; i<j; i++, j--) {
        c = s[i];
        s[i] = s[j];
        s[j] = c;
    }
}

void itoa(int n, char s[])
{
    int i, sign;

    if ((sign = n) < 0)  /* записываем знак */
        n = -n;          /* делаем n положительным числом */
    i = 0;
    do {       /* генерируем цифры в обратном порядке */
        s[i++] = n % 10 + '0';   /* берем следующую цифру */
    } while ((n /= 10) > 0);     /* удаляем */
    if (sign < 0)
        s[i++] = '-';
    s[i] = '\0';
    reverse(s);
}

// запись в начало строки с прерыванием
int int_to_start_bit_string(int n, char* array) {
	if(n == 1 || n == 0) {
		array[0] = n + 48;
		array[1] = 0;
		return 1;
	}
	int m = 1;
	for (;m*2 <= n; m*=2) {}
	int i = 0;
	for(;m > 0; i++) {
		array[i] = (n >= m) + 48;
		assert(array[i] == 48 || array[i] == 49);
		if (array[i] == 49) n = n - m;
		m = m / 2;
	}
	array[i] = 0;
	return i;
}

// запись в конец строки на всю ее длинну
void int_to_end_bit_string(int n, char *array, int len) {
	int m = pow(2, len - 1);

	for(int i = 0; i < len && n != 0; i++) {
		array[i] = (n / m) + 48;
		assert(array[i] == 48 || array[i] == 49);
		if (array[i] == 49) n = n - m;
		m = m / 2;
	}
}

// запись в середину на фиксированный размер
int int_to_bit_string_fixed(int n, int write_size, char* array) {
	int m = pow(2, write_size - 1);
	for(int i = 0; i < write_size; i++) {
		array[i] = (n / m) + 48;
		assert(array[i] == 48 || array[i] == 49);
		if (array[i] == 49) n = n - m;
		m = m / 2;
	}
	return write_size; // array[write_size++];
}

int bit_string_to_int(const char *s, int len) {
    int res = 0;

    for (int i = 0; i < len; i++) {
        // Сдвигаем результат влево
        res <<= 1;

        // Просто берем значение байта (0 или 1) и добавляем в младший бит
        // Теперь мы не сравниваем с '1', а работаем с самим значением
        if ((s[i] - 48) & 1) {
            res |= 1;
        }
    }
    return res;
}

char* decode(int *src, int src_len, char** mnemonics, char max_opcode) {
    char* dest = malloc(64 * sizeof(char));
       for (int i = 0; i < 8; i++) {
           char bit_string[8] = "00000000";
           int_to_end_bit_string(src[i], bit_string, 8);

           for (int j = 0; j <= max_opcode; j++) {
               if(mnemonics[j] == 0) continue;

               char mnemonics_opcode[8] = "00000000";
               int used_bits = int_to_start_bit_string(j, mnemonics_opcode);
               assert(bit_string_to_int(mnemonics_opcode, used_bits) == j );

               if(strstr(bit_string,  mnemonics_opcode) != bit_string) continue;

               assert(used_bits == 1 || used_bits == 4 || used_bits == 6);

               strcat(dest, mnemonics[j]);
               strcat(dest, " ");

               int reg_bit_size = 8 - used_bits ;

               int operands_count = 1;
               if (reg_bit_size == 4) {
                   operands_count++;
                   reg_bit_size=2;
               }

            assert(~(j == 0) | (reg_bit_size == 7));
			assert(~(j != 0) | (reg_bit_size == 2));

			if (j == 0) {
			    int operand = bit_string_to_int(bit_string + used_bits, reg_bit_size);
				char operand_str[20];
				itoa(operand, operand_str);
				strcat(dest, operand_str);
			} else {
			    for (int k = 0; k < operands_count; k++) {
			        char operand = bit_string_to_int(bit_string + used_bits + (reg_bit_size * k), reg_bit_size);
					operand = operand + 65;
					char operand_str[] = {operand, '\0'};
					strcat(dest, operand_str);
					if (k < operands_count - 1) strcat(dest, ", ");
				}
			}
			strcat(dest, "\n");
			break;
            }
       }

       printf("result is: \n%s", dest);
       return dest;
}

int main(int argc, char **argv) {
    char max_opcode = 49;
	char **mnemonics = calloc(max_opcode + 1, sizeof(char*));

	mnemonics[0]  = "MOVI"; // -> "0/0000000"
	mnemonics[8]  = "ADD";  // -> "1000/0000"
	mnemonics[9]  = "SUB";  // -> "1001/0000"
	mnemonics[10] = "MUL";  // -> "1010/0000"
	mnemonics[11] = "DIV";  // -> "1011/0000"
	mnemonics[48] = "IN";   // -> "110000/00"
	mnemonics[49] = "OUT";  // -> "110001/00"

	int src[8] = {0};

	for (int i = 0; i < 8 && scanf("%x", &src[i]) == 1; i++) { }
	printf("\n");

	char * dest = decode(src, 8, mnemonics, max_opcode);

    free(dest);
    free(mnemonics);

    return 0;
}
