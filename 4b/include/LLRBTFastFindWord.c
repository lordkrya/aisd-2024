#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "LLRBTree.h"
#include "list.h"
#include "utilities.h"

LLRBTree *LLRBTFastCreate(FILE *fl) {
	LLRBTree *tree = LLRBTCreate();
	char *str = NULL, *word = NULL;
	int res = 0;
	for (int i = 1; 1; i++) {
		str = readLine(fl, "\n");
		if (!str) break;
		word = strtok(str, " ");
		while (word) {
			if (LLRBTInsert(tree, word, i)) NULL;
			word = strtok(NULL, " ");
		}
		free(str);
	}
	return tree;
}

unsigned int *LLRBTFastFind(LLRBTree *tree, char *key, int *size) {
	LLRBNode *node = LLRBTFind(tree, key);
	if (!node) return NULL;
	return LToVector(&(node->list), size);
}
