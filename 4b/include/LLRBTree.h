#ifndef DEFENDER_LLRBTREE
#define DEFENDER_LLRBTREE

#include "list.h"

// Перечесление цветов узла для LLRB дерева
typedef enum Color {
	BLACK,
	RED,
} LLRBColor;


// LLRB дерево
typedef struct Node {
	LLRBColor color;
	char *key;
	List *list;
	struct Node *right, *left, *parent;
} LLRBNode;

// Заголовок LLRB дерева
typedef struct Tree {
	LLRBNode *head;
} LLRBTree;


// Создание дерева
LLRBTree *LLRBTCreate();

// Удаление дерева
void LLRBTFree(LLRBTree *tree);

// Получить корень дерева
LLRBNode *LLRBTGetRoot(LLRBTree *tree);


// Вставка в дерево
int LLRBTInsert(LLRBTree *tree, char *key, unsigned int info);

// Удаление из дерева
int LLRBTRemove(LLRBTree *tree, char *key, unsigned int release);

// Вывод дерева в обратном диапазоне
void LLRBTPrintNRange(LLRBTree *tree, char *start, char *end);

// Поиск по ключу и версии
LLRBNode *LLRBTFind(LLRBTree *tree, char *key);

// Поиск минимального ключа с определённой версией
LLRBNode *LLRBTSpecFind(LLRBTree *tree);

// Функция для обхода
LLRBNode *LLRBTParsing(LLRBNode *node, char mode);

// Вывод ключа узла в stdin
void LLRBTPrintNode(LLRBNode *node);

// Вывод дерева в консоль
void LLRBTPrintFullBT(LLRBTree *tree);


// Функция для таймирования
int LLRBTGenTime(unsigned int start, unsigned int end, unsigned int step, unsigned int count, int mode, FILE *fl);

// Рендер дерева в tree.png
void LLRBTRender(LLRBTree *tree);


// Создание дерева для файла вида: слово - номер строки
LLRBTree *LLRBTFastCreate(FILE *fl);

// Поиск номеров строк, где находиться необходимое слово
unsigned int *LLRBTFastFind(LLRBTree *tree, char *key, int *size);

#endif