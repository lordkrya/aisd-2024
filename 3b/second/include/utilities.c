#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "utilities.h"

char *readLine(FILE *fl, const char *mode) {
	char *str = NULL, specifier[10] = "%63[^";
	char buffer[64];
	int len = 1, res = 0;
	
	strcat(specifier, mode);
	strcat(specifier, "]s");

	while ((res = fscanf(fl, specifier, buffer)) != EOF && res != 0) {
		len += 64;
		str = (char*) realloc(str, sizeof(char) * len);
		if (str == NULL) {
			return NULL;
		}
		memcpy(str + len - 65, buffer, 64);
	}

	if (fgetc(fl) == '\n' && str == NULL) {
		str = (char*) calloc(1, sizeof(char));
	}
	clearerr(fl);
	return str;
}

unsigned int readUInt(unsigned int *a, FILE *fl) {
	int res = 0;
	char c = 0;

	while (!(res = fscanf(fl, "%u", a)) || *a < 0) {
		printf("Ошибка ввода беззнакового целого числа\n");
		while ((c = fgetc(fl)) != '\n' && c != EOF);
	}
	fgetc(fl);
	
	clearerr(fl);
	return res;
}

int readInt(int *a, FILE *fl) {
	int res = 0;
	char c = 0;

	while (!(res = fscanf(fl, "%d", a))) {
		printf("Ошибка ввода целого числа\n");
		while ((c = fgetc(fl)) != '\n' && c != EOF);
	}
	fgetc(fl);
	
	clearerr(fl);
	return res;
}


FILE *openFile(FILE *fl, const char *mode) {
	FILE *res = 0;
	char *name = readLine(fl, "\n");
	if (!name) return NULL;

	while (!(res = fopen(name, mode))) {
		printf("Ошибка открытия файла\n");
		free(name);
		name = readLine(fl, "\n");
		if (!name) return NULL;
	}
	free(name);
	clearerr(fl);
	return res;
}
