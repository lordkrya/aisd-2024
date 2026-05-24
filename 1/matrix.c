#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "matrix.h"

int readint(int *x) {
	char c = 0;
	int res = 0;

	while ((res = scanf("%d", x)) == 0) {
		printf("Ошибка ввода\n");
		while ((c = getchar()) != '\n' && c != EOF);
	}
	return res;
}

int readNameFile(Matrix *mtx, char *print) {
	char name[128];
	printf("%s", print);
	if (fgets(name, 128, stdin) == NULL) {
		if (feof(stdin)) return -1;
		return readNameFile(mtx, "Ошибка ввода, попробуйте ещё раз:\n");
	}
	name[strcspn(name, "\n")] = '\0';
	return openFile(mtx, name);
}

void errManager(int ID) {
	switch (ID) {
		case 1:
			printf("Не удалось выделить память под матрицы\n");
			break;
		case 2:
			printf("Не удалось открыть файл\n");
			break;
		case 3:
			printf("Не удалось выделить память под строку матрицы\n");
			break;
	}
}

int main() {
	int res = 0;

	Matrix *mtx = newMatrix();
	Matrix *newMtx = newMatrix();
	if (!(mtx && newMtx)) {
		errManager(1);
		return 1;
	}

	if (res = readNameFile(mtx, "Введите путь к исходной матрице\n")) {
		if (res == -1) return 0;
		errManager(2);
		return 2;
	}

	if (res = readNameFile(newMtx, "Введите путь к результирующей матрице\n")) {
		if (res == -1) return 0;
		errManager(2);
		return 2;
	}
	
	if (readHeadMatrix(mtx)) {
		errManager(3);
		return 3;
	}
	
	if (resultVector(mtx, newMtx) != 0) {
		errManager(3);
		return 3;
	}
	
	clearMatrix(newMtx);
	clearMatrix(mtx);
	return 0;
}
