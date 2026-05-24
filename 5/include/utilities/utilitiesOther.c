#include <stdlib.h>

#include "utilities.h"

char *strGen(int n) {
	char *str = (char*) calloc((n + 1), sizeof(char));
	for (int i = 0; i < n; i++) {
		str[i] = rand() % 26 + 97;
	}
	str[n] = '\0';
	return str;
}
