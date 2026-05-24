#include <stdlib.h>
#include <stdio.h>

#include "../include/utilities.h"
#include "../include/LLRBTree.h"
#include "manager.h"

void errManager(int err) {
	switch(err) {
		case 1:
			printf("Не удалось выделить память под LLRB дерево\n");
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

int addM(LLRBTree *tree, FILE *fl) {
	char *key = NULL;
	unsigned int info = 0;
	if (!(key = readLine(fl, " \n"))) return -1;
	if (readUInt(&info, fl) == -1) {
		free(key);
		return -1;
	}
	if (LLRBTInsert(tree, key, info)) return 2;
	free(key);
	return 0;
}

int removeM(LLRBTree *tree) {
	char *key = 0;
	unsigned int release = 0;
	if (!(key = readLine(stdin, " \n"))) return -1;
	if (readUInt(&release, stdin) == -1) return -1;
	if (LLRBTRemove(tree, key, release)) printf("Элемент не найден\n");
	free(key);
	return 0;
}

int printM(LLRBTree *tree) {
	char *start = 0, *end = 0;
	if (!(start = readLine(stdin, " \n"))) return -1;
	if (!(end = readLine(stdin, " \n"))) return -1;
	LLRBTPrintNRange(tree, start, end);
	free(start);
	free(end);
	return 0;
}

int findM(LLRBTree *tree) {
	char *key = 0;
	if (!(key = readLine(stdin, " \n"))) return -1;
	LLRBTPrintNode(LLRBTFind(tree, key));
	printf("\n");
	free(key);
	return 0;
}

void findSpecM(LLRBTree *tree) {
	LLRBTPrintNode(LLRBTSpecFind(tree));
}

int readFileM(LLRBTree *tree) {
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

int fastFindM(LLRBTree *tree) {
	int size = 0;
	char *key = NULL;
	if (!(key = readLine(stdin, " \n"))) return -1;
	unsigned int *vct = LLRBTFastFind(tree, key, &size);
	if (!vct) {
		printf("Слово не найдено\n");
	} else {
		printf("Слово <%s> встречается в следующих строках:\n", key);
		for (int i = 0; i < size; i++) printf("%u ", vct[i]);
		free(vct);
	}
	free(key);
	return 0;
}

int manager(LLRBTree **tree) {
	int menu = 0, res = 0;
	while (1) {
		printf("\nВыберите ID операции:\n\
[1] - Добавление элемента\n\
[2] - Удаление элемента\n\
[3] - Обход дерева в диапазоне\n\
[4] - Поиск элемента по ключу\n\
[5] - Специальный поиск элемента\n\
[6] - Вывод дерева\n\
[7] - Рендер дерева в tree.png\n\
[8] - Считать дерево из файла\n\
[9] - Быстрый поиск слов в текстовом файле\n\
[10] - Сгенерировать дерево для быстрого поиска\n\
[11] - Пересоздать бинарное дерево\n\
Для завершения: 0/EOF\n");
		if (readInt(&menu, stdin) == -1) return 0;
		
		switch(menu) {
			case 1:
				printf("Введите ключ и значение элемента\n");
				res = addM(*tree, stdin);
				if (res > 0) return res;
				break;
				
			case 2:
				printf("Введите ключ и версию\n");
				removeM(*tree);
				break;
			
			case 3:
				printf("Введите диапазон вида: '20 40' => [-inf, 20] U [40, +inf]\n");
				printM(*tree);
				break;
			
			case 4:
				printf("Введите ключ элемента\n");
				findM(*tree);
				break;
			
			case 5:
				printf("Элемент с минимальным значением ключа\n");
				findSpecM(*tree);
				break;
				
			case 6:
				printf("\n--- Дерево ---\n");
				LLRBTPrintFullBT(*tree);
				printf("--------------\n");
				break;
				
			case 7:
				LLRBTRender(*tree);
				break;
				
			case 8:
				printf("Введите путь к файлу:\n");
				res = readFileM(*tree);
				if (res > 0) return res;
				break;
				
			case 9:
				printf("Введите слово, чтобы узнать его расположение в файле:\n");
				fastFindM(*tree);
				break;
			
			case 10:
				printf("Введите путь к текстовому файлу для быстрого поиска слов:\n");
				FILE *fl = openFile(stdin, "r");
				if (!fl) break;
				LLRBTFree(*tree);
				*tree = LLRBTFastCreate(fl);
				if (!(*tree)) return 1;
				fclose(fl);
				break;
			
			case 11:
				LLRBTFree(*tree);
				*tree = LLRBTCreate();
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
	0 - функция LLRBTInsert\n\
	1 - функция LLRBTRemove\n\
	2 - функция LLRBTParsing\n\
	3 - функция LLRBTFind\n");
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
		res = LLRBTGenTime(start, end, step, count, mode, fl);
		fclose(fl);
		return res;
	}
	return 0;
}
