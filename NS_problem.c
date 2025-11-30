#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#if 0
void print_converted(unsigned long long n, unsigned int base) {
	int max_len = base * CHAR_BIT;
	int arr[max_len];
	int divisible = n;
	int i = 0;
  	for (; divisible != 0; i++) {
		arr[i] = divisible % base;
		divisible = divisible / base;
	} 
	
  	printf("\n");

  	for (i = i - 1; i >= 0; i--) {
     		printf("%d", arr[i]);
  	}
}
#endif

void print_converted(unsigned long long n, unsigned int base) {
    if (n == 0) return;
    print_converted(n / base, base);
    printf("%d", n % base);
}

int main() {
    unsigned long long x;
    int y;
    int res = scanf("%llu%d", &x, &y);
    if (res != 2 || y == 0) {
        printf("%s\n", "Wrong input");
        abort();
    }
    print_converted(x, y);
    return 0;
}
