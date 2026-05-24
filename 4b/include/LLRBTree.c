#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "LLRBTree.h"
#include "stack.h"

LLRBTree *LLRBTCreate() {
	return (LLRBTree*) calloc(1, sizeof(LLRBTree));
}

LLRBNode *LLRBTParsing(LLRBNode *node, char mode) {
	static LLRBNode *current = NULL;
	static LLRBStack *stack = NULL;
	
	if (node || mode) {
		SFree(&stack);
		if (mode) return NULL;
		current = node;
	}
	
	while (current) {
		SPush(&stack, current);
		current = current->left;
	}
	
	if (!SPop(&stack, &current)) {
		LLRBNode *prevCurrent = current;
		current = current->right;
		return prevCurrent;
	}
	return NULL;
}

// Очистка памяти для узла
void LLRBNFree(LLRBNode *node) {
	LFree(&(node->list));
	free(node->key);
	free(node);
}

void LLRBTFree(LLRBTree *tree) {
	LLRBNode *ptr = LLRBTParsing(tree->head, 0);
	while (ptr) {
		LLRBNFree(ptr);
		ptr = LLRBTParsing(NULL, 0);
	}
	free(tree);
}

LLRBNode *LLRBTGetRoot(LLRBTree *tree) {
	return tree->head;
}


// Является ли узел красным
int LLRBTIsRed(LLRBNode *node) {
	if (node && node->color == RED) return 1;
	return 0;
}

// Смена цветов между узлами
void LLRBTSwitchColors(LLRBNode *first, LLRBNode *second) {
	LLRBColor color = first->color;
	first->color = second->color;
	second->color = color;
}

// Левый поворот дерева
LLRBNode *LLRBTRotateLeft(LLRBTree *tree, LLRBNode *node) {
	LLRBNode* child = node->right;
	LLRBNode* grandChild = child->left;
	LLRBNode *parent = node->parent;
	if (grandChild) grandChild->parent = node;
	
	child->left = node;
	child->parent = node->parent;
	
	node->right = grandChild;
	node->parent = child;
	
	if (parent) {
		if (parent->left == node) {
			parent->left = child;
		} else {
			parent->right = child;
		}
	} else {
		tree->head = child;
	}
	return child;
}

// Правый поворот дерева
LLRBNode *LLRBTRotateRight(LLRBTree *tree, LLRBNode *node) {
	LLRBNode *child = node->left;
	LLRBNode *grandChild = child->right;
	LLRBNode *parent = node->parent;
	if (grandChild) grandChild->parent = node;
	
	child->right = node;
	child->parent = node->parent;
	
	node->left = grandChild;
	node->parent = child;
	
	if (parent) {
		if (parent->left == node) {
			parent->left = child;
		} else {
			parent->right = child;
		}
	} else {
		tree->head = child;
	}
	return child;
}

// Восстановление свойств LLRB дерева
void LLRBTBalancing(LLRBTree *tree, LLRBNode *node) {
	while (node) {
		if (LLRBTIsRed(node->right) && !LLRBTIsRed(node->left)) {
			node = LLRBTRotateLeft(tree, node);
			LLRBTSwitchColors(node, node->left);
		}
		
		if (LLRBTIsRed(node->left) && LLRBTIsRed(node->left->left)) {
			node = LLRBTRotateRight(tree, node);
			LLRBTSwitchColors(node, node->right);
		}
		
		if (LLRBTIsRed(node->left) && LLRBTIsRed(node->right)) {
			node->color = RED;
			node->left->color = BLACK;
			node->right->color = BLACK;
		}
		node = node->parent;
	}
}

// Поиск потенциального родителя для вставки элемента, если ключ повторяется, то функция вернёт узел с повторением
LLRBNode *LLRBTFindPParent(LLRBTree *tree, char *key) {
	LLRBNode *ptr = tree->head, *prevPtr = NULL;
	while (ptr) {
		prevPtr = ptr;
		if (strcmp(key, ptr->key) > 0) {
			ptr = ptr->right;
		} else {
			if (strcmp(key, ptr->key) < 0) {
				ptr = ptr->left;
			} else {
				return ptr;
			}
		}
	}
	return prevPtr;
}

int LLRBTInsert(LLRBTree *tree, char *key, unsigned int info) {
	LLRBNode *parent = LLRBTFindPParent(tree, key);	
	if (parent && strcmp(key, parent->key) == 0) {
		LAdd(&(parent->list), info);
		return 0;
	}

	LLRBNode *newNode = (LLRBNode*) calloc(1, sizeof(LLRBNode));
	if (!newNode) return 2;

	newNode->parent = parent;
	newNode->key = strdup(key);
	newNode->color = RED;
	LAdd(&(newNode->list), info);
	
	if (!parent) {
		tree->head = newNode;
		newNode->color = BLACK;
		return 0;
	}
	
	if (strcmp(key, parent->key) > 0) {
		parent->right = newNode;
	} else {
		parent->left = newNode;
	}
	LLRBTBalancing(tree, parent);
	tree->head->color = BLACK;
	return 0;
}


// Инверсия цвета
void LLRBTInversionColor(LLRBNode *node) {
	if (node) {
		if (node->color == RED) node->color = BLACK;
		else node->color = RED;
	}
}

// Двойной поворот влево
LLRBNode *LLRBTMoveRedLeft(LLRBTree *tree, LLRBNode *node) {
	if (node->right && LLRBTIsRed(node->right->left)) {
		node->right->left->color = node->color;
		node->color = BLACK;
		node->right->color = BLACK;
		node->left->color = RED;
		
		LLRBTRotateRight(tree, node->right);
		node = LLRBTRotateLeft(tree, node);
	} else {
		LLRBTInversionColor(node);
		LLRBTInversionColor(node->right);
		LLRBTInversionColor(node->left);
	}
	return node;
}

// Особый поворот вправо
LLRBNode *LLRBTMoveRedRight(LLRBTree *tree, LLRBNode *node) {
	if (node->left && LLRBTIsRed(node->left->left)) {
		LLRBTInversionColor(node->right);
		node->left->color = node->color;
		LLRBTInversionColor(node->left->left);
		node->color = BLACK;
		
		node = LLRBTRotateRight(tree, node);
	} else {
		LLRBTInversionColor(node);
		LLRBTInversionColor(node->right);
		LLRBTInversionColor(node->left);
	}
	return node;
}

// Поиск жертвы для функции удаления
LLRBNode *LLRBTRemoveMin(LLRBTree *tree, LLRBNode *node, List **list, char **key) {
	while (node->left) {
		if (!LLRBTIsRed(node->left) && !LLRBTIsRed(node->left->left)) node = LLRBTMoveRedLeft(tree, node);
		node = node->left;
	}
	*list = node->list;
	*key = node->key;
	
	LLRBNode *parent = node->parent;
	if (parent->left == node) parent->left = NULL;
	else parent->right = NULL;
	free(node);
	return parent;
}

// Удаление узла, узел должен существовать
void LLRBTRemoveNode(LLRBTree *tree, char *key) {
	LLRBNode *node = tree->head, *parent = NULL;
	while (1) {
		if (strcmp(key, node->key) < 0) {
			if (!LLRBTIsRed(node->left) && !LLRBTIsRed(node->left->left)) node = LLRBTMoveRedLeft(tree, node);
			node = node->left;
		} else {
			if (LLRBTIsRed(node->left)) {
				node = LLRBTRotateRight(tree, node);
				LLRBTSwitchColors(node, node->right);
			}
			if (strcmp(key, node->key) == 0 && !node->right) {
				parent = node->parent;
				if (parent) {
					if (parent->left == node) parent->left = NULL;
					else parent->right = NULL;
				}
				LLRBNFree(node);
				break;
			}
			if (!LLRBTIsRed(node->right) && !LLRBTIsRed(node->right->left)) node = LLRBTMoveRedRight(tree, node);
			
			if (strcmp(key, node->key) == 0) {
				free(node->key);
				LFree(&node->list);
				parent = LLRBTRemoveMin(tree, node->right, &node->list, &node->key);
				break;
			} else {
				node = node->right;
			}
		}
	}
	if (parent) {
		LLRBTBalancing(tree, parent);
		tree->head->color = BLACK;
	} else {
		tree->head = NULL;
	}
}

int LLRBTRemove(LLRBTree *tree, char *key, unsigned int release) {
	LLRBNode *ptr = LLRBTFind(tree, key);
	if (!ptr) return 1; 
	
	if (LDel(&ptr->list, release)) return 1;
	if (!ptr->list) {
		LLRBTRemoveNode(tree, key);
	}
	return 0;
}


void LLRBTPrintNode(LLRBNode *node) {
	printf("%s ", node->key);
}

// Вывод всех ключей меньших некоторому значению в поддереве
void LLRBTPrintLess(LLRBNode *node, char *start) {
	while (node && strcmp(start, node->key) < 0) node = node->left;
	
	if (node) {
		node = LLRBTParsing(node, 0);
		while (node && strcmp(start, node->key) >= 0) {
			LLRBTPrintNode(node);
			node = LLRBTParsing(NULL, 0);
		}
		LLRBTParsing(NULL, 1);
	}
}

// Вывод всех ключей больших некоторому значению
void LLRBTPrintMore(LLRBNode *node, char *end) {
	while (node && strcmp(end, node->key) > 0) node = node->right;
	
	if (node) {
		node = LLRBTParsing(node, 0);
		while (node && strcmp(end, node->key) > 0) {
			node = LLRBTParsing(NULL, 0);
		}
		
		while (node) {
			LLRBTPrintNode(node);
			node = LLRBTParsing(NULL, 0);
		}
	}
}

void LLRBTPrintNRange(LLRBTree *tree, char *start, char *end) {
	LLRBTPrintLess(tree->head, start);
	LLRBTPrintMore(tree->head, end);
	printf("\n");
}

LLRBNode *LLRBTFind(LLRBTree *tree, char *key) {
	LLRBNode *ptr = LLRBTFindPParent(tree, key);
	if (strcmp(key, ptr->key)) return NULL;
	return ptr;
}

LLRBNode *LLRBTSpecFind(LLRBTree *tree) {
	LLRBNode *ptr = tree->head;
	while (ptr->left) ptr = ptr->left;
	return ptr;
}

// Вывод в виде дерева
void LLRBTPrintFullBTN(LLRBNode *node, int depth) {
	if (node) {
		LLRBTPrintFullBTN(node->right, depth + 1);
		for (int i = 0; i < depth; i++) printf("\t");
		printf("%s", node->key);
		
		if (node->color == RED) printf("R");
		else printf("B");
		
		if (node->right && node->left) {
			printf("<");
		} else {
			if (node->right) {
				printf("/");
			} else {
				if (node->left) {
					printf("\\");
				} else {
					printf("|");
				}
			}
		}
		
		printf("\n");
		LLRBTPrintFullBTN(node->left, depth + 1);
	}
}

void LLRBTPrintFullBT(LLRBTree *tree) {
	LLRBTPrintFullBTN(tree->head, 0);
}
