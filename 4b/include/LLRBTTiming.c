#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#include "LLRBTree.h"
#include "utilities.h"

// Рандмно генерирует size элементов и добавляет в дерево
int LLRBTRandomGen(LLRBTree *tree, unsigned int size) {
	for (; size != 0; size--) {
		char *str = strGen(rand() % 25);
		if (LLRBTInsert(tree, str, rand())) return 2;
		free(str);
	}
	return 0;
}

// Проводит таймирование функции для дерева tree
int LLRBTTimingTest(LLRBTree *tree, int mode, FILE *fl) {
	clock_t start = 0;
	char **key = NULL;
	unsigned int *info = NULL;
	switch (mode) {
		case 0:
			key = (char**) calloc(1000, sizeof(char*));
			info = (unsigned int*) calloc(1000, sizeof(unsigned int));
			for (int i = 0; i < 1000; i++) {
				key[i] = strGen(rand() % 25);
				info[i] = rand();
			}
			
			start = clock();
			for (int i = 0; i < 1000; i++) {
				if (LLRBTInsert(tree, key[i], info[i])) return 2;
			}
			
			for (int i = 0; i < 1000; i++) free(key[i]);
			free(key);
			free(info);
			break;
		
		case 1:
			key = (char**) calloc(1000, sizeof(char*));
			for (int i = 0; i < 1000; i++) {
				key[i] = strGen(rand() % 25);
			}
			
			start = clock();
			for (int i = 0; i < 1000; i++) {
				LLRBTRemove(tree, key[i], 0);
			}
			
			for (int i = 0; i < 1000; i++) free(key[i]);
			free(key);
			break;
		
		case 2:
			start = clock();
			LLRBTParsing(LLRBTGetRoot(tree), 0);
			while (LLRBTParsing(NULL, 0));
			break;
		
		default:
			key = (char**) calloc(1000, sizeof(char**));
			for (int i = 0; i < 1000; i++) {
				key[i] = strGen(rand() % 25);
			}
			
			start = clock();
			for (int i = 0; i < 1000; i++) {
				LLRBTFind(tree, key[i]);
			}
			
			for (int i = 0; i < 1000; i++) free(key[i]);
			free(key);
	}
	fprintf(fl, "%lf ", ((double) (clock() - start)) / CLOCKS_PER_SEC);
	return 0;
}

int LLRBTGenTime(unsigned int start, unsigned int end, unsigned int step, unsigned int count, int mode, FILE *fl) {
	srand(time(NULL));
	for (; start <= end; start += step) {
		for (int i = 0; i < count; i++) {
			LLRBTree *tree = LLRBTCreate();
			if (!tree) return 1;

			if (LLRBTRandomGen(tree, start)) return 2;
			
			if (LLRBTTimingTest(tree, mode, fl)) return 2;
			
			LLRBTFree(tree);
		}
		fprintf(fl, "\n");
	}
	return 0;
}
