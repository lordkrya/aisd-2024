#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#include "binTree.h"

// Рандмно генерирует size элементов и добавляет в дерево
int randomGenBT(bTree *tree, unsigned int size) {
	for (; size != 0; size--) {
		if (addBT(tree, rand(), (DATATYPE_INFO) rand())) return 2;
	}
	return 0;
}

// Проводит таймирование функции для дерева tree
int timingTestBT(bTree *tree, int mode, FILE *fl) {
	clock_t start = 0;
	unsigned int *key = NULL;
	DATATYPE_INFO *info = NULL;
	switch (mode) {
		case 0:
			key = (unsigned int*) calloc(1000, sizeof(unsigned int));
			info = (DATATYPE_INFO*) calloc(1000, sizeof(DATATYPE_INFO));
			for (int i = 0; i < 1000; i++) {
				key[i] = rand();
				info[i] = (DATATYPE_INFO) rand();
			}
			
			start = clock();
			for (int i = 0; i < 1000; i++) {
				if (addBT(tree, key[i], info[i])) return 2;
			}
			free(key);
			free(info);
			break;
		
		case 1:
			key = (unsigned int*) calloc(1000, sizeof(unsigned int));
			for (int i = 0; i < 1000; i++) {
				key[i] = rand();
			}
			
			start = clock();
			for (int i = 0; i < 1000; i++) {
				delBT(tree, rand());
			}
			free(key);
			break;
		
		case 2:
			parsingBT(tree);
			break;
		
		default:
			key = (unsigned int*) calloc(1000, sizeof(unsigned int));
			for (int i = 0; i < 1000; i++) {
				key[i] = rand();
			}
			
			start = clock();
			for (int i = 0; i < 1000; i++) {
				findBT(tree, rand(), 0);
			}
			free(key);
	}
	fprintf(fl, "%lf ", ((double) (clock() - start)) / CLOCKS_PER_SEC);
	return 0;
}

int genTimeBT(unsigned int start, unsigned int end, unsigned int step, unsigned int count, int mode, FILE *fl) {
	srand(time(NULL));
	int res = 0;
	for (; start <= end; start += step) {
		for (int i = 0; i < count; i++) {
			bTree *tree = createBT();
			if (!tree) return 1;

			res = randomGenBT(tree, start);
			if (res) return res;
			
			res = timingTestBT(tree, mode, fl);
			if (res) return res;
			
			freeBT(tree);
		}
		fprintf(fl, "\n");
	}
	return 0;
}
