#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MATCHES 10

int main() {
	regex_t regex;
	int res;
	char BUFFER[128];
	const char *sz1 = "hello world test";
	const char *pattern1 = "wo.*d";
	regmatch_t matches [MAX_MATCHES];

	res = regcomp (&regex, pattern1, REG_EXTENDED);
	if (res) {
		regerror(res, &regex, BUFFER, sizeof(BUFFER));
		fprintf(stderr, "Regex match failed: %s\n", BUFFER);
		exit(EXIT_FAILURE);
	}

	printf("Nsubs = %zu\n", regex.re_nsub);
	res = regexec(&regex, sz1, MAX_MATCHES, matches, 0);
	if (!res) {
		for (size_t i = 0; i <= regex.re_nsub; i++ ) {
			char buff[20] = "";
			printf("szso[%zu]=%11d\n", i, matches[i].rm_so);
			printf("szeo[%zu]=%11d\n", i, matches[i].rm_eo);
			memcpy(buff, sz1 + matches[i].rm_so, matches[i].rm_eo);
			printf("group[%zu]: [%s]\n", i, buff);
		}
		
	}
}
