#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <math.h>

#define DATA_TYPE_MAIN float // Тип данных с которым работает функция обработки
#define INF 10 // Количество членов ряда для расчёта функции

#include "../include/vectorTable.h"
#include "processSimulation.h"


// Структура, хранящая параметры, выбранные пользователем
// countKnot - количество ведомый узлов
// mn - начало отрезка
// mx - конец отрезка
// chanceR - шанс записи во входной поток
// chanceD - шанс выполнения задачи
// chanceW - шанс чтения из выходного потока
typedef struct Params {
	int countKnot;
	int mn;
	int mx;
	float chanceR;
	float chanceD;
	float chanceW;
} Params;


// Проверка параметров вводимых пользователем
int checkfields(Params *var) {
	if (var->countKnot < 1) return 1;
	if (var->mn > var->mx) return 2;
	if (var->chanceR > 1 || var->chanceD > 1 || var->chanceW > 1) return 3;
	if (var->chanceR <= 0 || var->chanceD <= 0 || var->chanceW <= 0) return 4; 
	return 0;
}

// Чтение из stdin
int readinput(int *a, int *b, int *c, float *d, float *e, float *f) {
	char ch = 0;
	int res = 0;
	while ((res = scanf("%d %d %d %f %f %f", a, b, c, d, e, f)) == 0) {
		printf("Ошибка ввода\n");
		while ((ch = getchar()) != '\n' && ch != EOF);
	}
	return res;
}

// Функция (x)!
float factorial(float x) {
	if (x <= 2) return x;
	return x * factorial(x - 1);
}

// Функция sin(x)
float operation(float x) {
	float sm = 0;
	for (float n = 1; n <= INF; n++) {
		sm += (powf(-1, n + 1) * powf(x*(M_PI/180), 2*n - 1)) / factorial(2*n - 1);
	}
	return sm;
}

// Функция управления главным узлом
int manager(Params *var, HeadVectorTable *table, MainKnot *knot) {
	DATA_TYPE_MAIN key = 0;
	DATA_TYPE_MAIN data = 0;
	int i = 0, writeN = 0;
	int corner = var->mn;

	srand(time(NULL));
	while (writeN != var->mx - var->mn + 1) {
		selectKnot(knot, i);
		if ((var->chanceR * 100 >= rand() % 100) && (corner <= var->mx)) {
			if (addTaskKnot(knot, corner)) return 1;
			corner++;
		}
		if (var->chanceD * 100 >= rand() % 100) {
			if (doTaskKnot(knot, operation) == 1) return 2;
		}
		if (var->chanceW * 100 >= rand() % 100) {
			if (!readTaskKnot(knot, &data, &key)) {
				if (addvTable(table, key, data)) return 3;
				writeN++;
			}
		}
		//printKnot(knot); //для подробного просмотра принципа работы узлов
		i = (i + 1) % var->countKnot;
	}
	return 0;
}

// Менеджер ошибок
void errManager(int ID) {
	switch (ID) {
		case 1:
			printf("Не удалось выделить память под элемент входного потока\n");
			break;
		case 2:
			printf("Не удалось выделить память под элемент выходного потока\n");
			break;
		case 3:
			printf("Не удалось выделить память под элемент результирующей таблицы\n");
			break;
		case 0:
			break;
	}
}

int main() {
	Params *var = (Params*) calloc(1, sizeof(Params));
	printf("Введите:\nКоличество узлов/Начальный угол/Конечный угол/Вероятность чтения/Вероятность обработки/Вероятность записи:\n");
	if (readinput(&(var->countKnot), &(var->mn), &(var->mx), &(var->chanceR), &(var->chanceD), &(var->chanceW)) == -1) {
		free(var);
		return 0;
	}
	while (checkfields(var)) {
		printf("Ошибка ввода\n");
		if (readinput(&(var->countKnot), &(var->mn), &(var->mx), &(var->chanceR), &(var->chanceD), &(var->chanceW)) == -1) {
			free(var);
			return 0;
		}
	}

	HeadVectorTable *table = newvTable(var->mx - var->mn + 1);
	MainKnot *knot = newKnot(var->countKnot, var->mx - var->mn + 1);

	int res = 0;
	if (res = manager(var, table, knot)) {
		errManager(res);
		return res;
	};

	sortKeyvTable(table);
	printvTable(table);

	free(var);
	clearKnot(knot);
	clearvTable(table);
	return 0;
}

