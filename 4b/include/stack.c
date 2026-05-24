#include <stdlib.h>
#include <stdio.h>

#include "stack.h"

void SFree(LLRBStack **list) {
	LLRBStack *ptr = *list, *prevPtr = NULL;
	while (ptr) {
		prevPtr = ptr;
		ptr = ptr->next;
		free(prevPtr);
	}
	*list = NULL;
}


void SPush(LLRBStack **list, INFO_STACK info) {
	LLRBStack *newNode = (LLRBStack*) calloc(1, sizeof(LLRBStack));
	if (!newNode) {
		printf("Недостаточно памяти\n");
		exit(0);
	}
	
	newNode->info = info;
	newNode->next = *list;
	*list = newNode;
}

int SPop(LLRBStack **list, INFO_STACK *res) {
	if (!*list) return 1;
	LLRBStack *ptr = *list;
	*res = ptr->info;
	*list = ptr->next;

	free(ptr);
	return 0;
}
