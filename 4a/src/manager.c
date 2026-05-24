#include <stdlib.h>
#include <stdio.h>

#include "../include/utilities.h"
#include "../include/binTree.h"
#include "manager.h"

void errManager(int err) {
	switch(err) {
		case 1:
			printf("Не удалось выделить память под дерево\n");
			break;
		
		case 2:
			printf("Не удалось выделить память под узел\n");
			break;
		
		case 0:
			break;
		
		default:
			printf("Неизвестный ID ошибки\n");
	}
}

int addM(bTree *tree, FILE *fl) {
	unsigned int key = 0, info = 0;
	if (readUInt(&key, fl) == -1) return -1;
	if (readUInt(&info, fl) == -1) return -1;
	if (addBT(tree, key, info)) return 2;
	return 0;
}

int removeM(bTree *tree) {
	unsigned int key = 0;
	if (readUInt(&key, stdin) == -1) return -1;
	if (delBT(tree, key)) printf("Элемент не найден\n");
	return 0;
}

int printM(bTree *tree) {
	unsigned int start = 0, end = 0;
	if (readUInt(&start, stdin) == -1) return -1;
	if (readUInt(&end, stdin) == -1) return -1;
	printBT(tree, start, end);
	return 0;
}

int findM(bTree *tree) {
	unsigned int key = 0, release = 0;
	if (readUInt(&key, stdin) == -1) return -1;
	if (readUInt(&release, stdin) == -1) return -1;
	printBTN(findBT(tree, key, release));
	return 0;
}

int findSpecM(bTree *tree) {
	unsigned int key = 0, release = 0;
	if (readUInt(&key, stdin) == -1) return -1;
	if (readUInt(&release, stdin) == -1) return -1;
	printBTN(specFindBT(tree, key, release));
	return 0;
}

int readFileM(bTree *tree) {
	FILE *fl = openFile(stdin, "r");
	if (!fl) return -1;
	int res = 0;
	while (res != -1) {
		res = addM(tree, fl);
		if (res > 0) return res;
	}
	fclose(fl);
	return 0;
}

int counterM(bTree *tree) {
	FILE *fl = openFile(stdin, "rb");
	if (!fl) return -1;
	unsigned int res = 1;
	unsigned int *key = (unsigned int*) calloc(1, sizeof(unsigned int));
	while (res == 1) {
		res = fread(key, sizeof(unsigned int), 1, fl);
		if (counterBT(tree, *key)) return 2;
	}
	free(key);
	fclose(fl);
	return 0;
}

int manager(bTree **tree) {
	int menu = 0, res = 0;
	while (1) {
		printf("\nВыберите ID операции:\n\
[1] - Добавление элемента\n\
[2] - Удаление элемента\n\
[3] - Обход дерева\n\
[4] - Поиск элемента по ключу\n\
[5] - Специальный поиск элемента\n\
[6] - Вывод дерева\n\
[7] - Рендер дерева в tree.png\n\
[8] - Считать дерево из файла\n\
[9] - Подсчёт частоты чисел в бин.файле\n\
[10] - Пересоздать бинарное дерево\n\
Для завершения: 0/EOF\n");
		if (readInt(&menu, stdin) == -1) return 0;
		
		switch(menu) {
			case 1:
				printf("Введите ключ и значение элемента\n");
				res = addM(*tree, stdin);
				if (res > 0) return res;
				break;
				
			case 2:
				printf("Введите ключ\n");
				removeM(*tree);
				break;
			
			case 3:
				printf("Введите диапазон вида: '20 40' => [20 ,40]\n");
				printM(*tree);
				break;
			
			case 4:
				printf("Введите ключ и версию элемента\n");
				findM(*tree);
				break;
			
			case 5:
				printf("Введите ключ и версию элемента следующего элемента\n");
				findSpecM(*tree);
				break;
				
			case 6:
				printf("\n--- Дерево ---\n");
				printFullBT(*tree);
				printf("--------------\n");
				break;
				
			case 7:
				printf("Введите параметры рендера:\n1 - с прошивкой, 2 - с двусторонней прошивкой, 0 - без прошивки\n");
				if (readInt(&menu, stdin) == -1) break;
				renderBT(*tree, menu);
				break;
				
			case 8:
				printf("Введите путь к файлу:\n");
				res = readFileM(*tree);
				if (res > 0) return res;
				break;
				
			case 9:
				printf("Введите путь к бин.файлу:\n");
				res = counterM(*tree);
				if (res > 0) return res;
				break;
			
			case 10:
				freeBT(*tree);
				*tree = createBT();
				if (!(*tree)) return 1;
				break;
				
			case 0:
				return 0;
				
			default:
				printf("Ошибка ввода ID операции\n");
		}
	}
}

int timeManager() {
	unsigned int start = 0, end = 0, step = 0, count = 0;
	int mode = 0, res = 0;
	
	printf("Введите путь к файлу:\n");
	FILE *fl = openFile(stdin, "a");
	if (fl) {
		printf("Введите start/end/step/count/mode:\n\
	0 - функция addBT\n\
	1 - функция delBT\n\
	2 - функция parsingBT\n\
	3 - функция findBT\n");
		if (readUInt(&start, stdin) == -1) {
			fclose(fl);
			return 0;
		}
		if (readUInt(&end, stdin) == -1) {
			fclose(fl);
			return 0;
		}
		if (readUInt(&step, stdin) == -1) {
			fclose(fl);
			return 0;
		}
		if (readUInt(&count, stdin) == -1) {
			fclose(fl);
			return 0;
		}
		if (readInt(&mode, stdin) == -1) {
			fclose(fl);
			return 0;
		}
		res = genTimeBT(start, end, step, count, mode, fl);
		fclose(fl);
		return res;
	}
	return 0;
}
