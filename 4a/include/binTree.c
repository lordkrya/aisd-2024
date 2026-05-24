#include <stdlib.h>
#include <stdio.h>

#include "binTree.h"

bTree *createBT() {
	return (bTree*) calloc(1, sizeof(bTree));
}

void *freeBT(bTree *tree) {
	bTNode *ptr = minBTN(tree->head), *prevPtr = NULL;
	while (ptr) {
		prevPtr = ptr;
		ptr = ptr->next;
		free(prevPtr);
	}
	free(tree);
}


bTNode *minBTN(bTNode *node) {
	bTNode *ptr = node, *prevPtr = NULL;
	while (ptr) {
		prevPtr = ptr;
		ptr = ptr->left;
	}
	return prevPtr;
}

bTNode *maxBTN(bTNode *node) {
	bTNode *ptr = node, *prevPtr = NULL;
	while (ptr) {
		prevPtr = ptr;
		ptr = ptr->right;
	}
	return prevPtr;
}

int addBT(bTree *tree, unsigned int key, DATATYPE_INFO info) {
	if (!tree) return 1;
	bTNode *ptr = tree->head, *prevPtr = NULL;
	unsigned int release = 0;
	
	while (ptr) {
		prevPtr = ptr;
		if (ptr->key > key) {
			ptr = ptr->left;
			continue;
		}
		if (ptr->key < key) {
			ptr = ptr->right;
		} else {
			if (ptr->release > release) release = ptr->release;
			ptr = ptr->right;
		}
	}
	
	ptr = (bTNode*) calloc(1, sizeof(bTNode));
	if (!ptr) return 2;
	ptr->key = key;
	ptr->info = info;
	ptr->release = release + 1;
	
	if (!prevPtr) {
		tree->head = ptr;
		return 0;
	}
	
	ptr->parent = prevPtr;
	if (prevPtr->key > key) {
		prevPtr->left = ptr;
		
		ptr->next = prevPtr;
		ptr->prev = prevPtr->prev;
		if (prevPtr->prev) prevPtr->prev->next = ptr;
		prevPtr->prev = ptr;
		return 0;
	} else {
		prevPtr->right = ptr;
		
		ptr->next = prevPtr->next;
		ptr->prev = prevPtr;
		if (prevPtr->next) prevPtr->next->prev = ptr;
		prevPtr->next = ptr;
		return 0;
	}
}

int counterBT(bTree *tree, unsigned int key) {
	bTNode *ptr = findBT(tree, key, 0);
	if (!ptr) return addBT(tree, key, 1);
	ptr->info += 1;
	return 0;
}

// Поиск необходимой версии узла
bTNode *findreleaseBTN(bTNode *node, unsigned int release) {
	unsigned int key = node->key;
	if (release == 0) {
		bTNode *res = NULL;
		res = node;
		while (node && node->key == key) {
			if (res->release < node->release) res = node;
			node = node->next;
		}
		return res;
	}
	
	while (node && node->key == key) {
		if (node->release == release) {
			return node;
		}
		node = node->next;
	}
	return NULL;
}

bTNode *findBT(bTree *tree, unsigned int key, unsigned int release) {
	if (!tree) return NULL;
	bTNode *ptr = tree->head;
	while (ptr) {
		if (ptr->key > key) {
			ptr = ptr->left;
			continue;
		}
		if (ptr->key < key) {
			ptr = ptr->right;
			continue;
		}
		if (ptr->key == key) {
			return findreleaseBTN(ptr, release);
		}
	}
	return NULL;
}

int delBT(bTree *tree, unsigned int key) {
	if (!tree) return 1;
	bTNode *ptr = findBT(tree, key, 0), *del = ptr, *under = NULL, *par = NULL;
	if (!ptr) return 2;
	
	if (ptr->left && ptr->right) del = ptr->next;
	if (del->left) {
		under = del->left;
	} else {
		under = del->right;
	}
	par = del->parent;
	
	if (del->prev) del->prev->next = del->next;
	if (del->next) del->next->prev = del->prev;
	
	if (under) under->parent = par;
	if (!par) {
		tree->head = under;
	} else {
		if (par->left == del) {
			par->left = under;
		} else {
			par->right = under;
		}
	}
	
	if (ptr != del) {
		ptr->key = del->key;
		ptr->info = del->info;
	}
	free(del);
	return 0;
}

void printBTN(bTNode *node) {
	if (node) {
		printf("%u: %u - ", node->release, node->key);
		printf(SPECIFIER_INFO, node->info);
		printf("\n");
	} else {
		printf("Узла не существует\n");
	}
}

void printBT(bTree *tree, unsigned int start, unsigned int end) {
	if (tree && tree->head) {
		bTNode *ptr = tree->head, *prevPtr = NULL;
		while (ptr) {
			prevPtr = ptr;
			if (ptr->key > start) {
				ptr = ptr->left;
				continue;
			}
			if (ptr->key < start) {
				ptr = ptr->right;
				continue;
			} else {
				break;
			}
		}

		if (prevPtr->key < start) prevPtr = prevPtr->next;
		
		while (prevPtr && prevPtr->key <= end) {
			printBTN(prevPtr);
			prevPtr = prevPtr->next;
		}
	} else {
		printf("Дерево пустое\n");
	}
}
 
void printFullBTN(bTNode *node, int depth) {
	if (node) {
		printFullBTN(node->left, depth + 1);
		for (int i = 0; i < depth; i++) printf("\t");
		printf("%u", node->key);
		if (node->right && node->left) {
			printf("<");
		} else {
			if (node->right) {
				printf("\\");
			} else {
				if (node->left) {
					printf("/");
				} else {
					printf("|");
				}
			}
		}
		printf("\n");
		printFullBTN(node->right, depth + 1);
	}
}

void printFullBT (bTree *tree) {
	printFullBTN(tree->head, 0);
}

bTNode *specFindBT(bTree *tree, unsigned int key, unsigned int release) {
	bTNode *node = findBT(tree, key, 0);
	while (node->next && node->next->key == key) node = node->next;
	return findreleaseBTN(node->next, release);
}

void parsingBT(bTree *tree) {
	bTNode *node = minBTN(tree->head);
	while (node) node = node->next;
}
