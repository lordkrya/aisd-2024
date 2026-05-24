#ifndef DEFENDER_STACK
#define DEFENDER_STACK

// Тип данных в стеке
#define INFO_STACK LLRBNode*

#include "LLRBTree.h"

// Стэк
typedef struct Stack {
	INFO_STACK info;
	struct Stack *next;
} LLRBStack;


// Очистка стэка
void SFree(LLRBStack **list);


// Добавление в стэк
void SPush(LLRBStack **list, INFO_STACK info);

// Чтение из стэка
int SPop(LLRBStack **list, INFO_STACK *res);

#endif