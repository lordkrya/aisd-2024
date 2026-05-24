#include <stdlib.h>
#include <stdio.h>

#include "list.h"

void LFree(List **list) {
	if (*list) {
		List *end = *list, *ptr = end->next, *prevPtr = NULL;
		while (ptr != end) {
			prevPtr = ptr;
			ptr = ptr->next;
			free(prevPtr);
		}
		free(ptr);
		*list = NULL;
	}
}


void LAdd(List **list, INFO_LIST info) {
	List *newNode = (List*) calloc(1, sizeof(List));
	if (!newNode) {
		printf("Недостаточно памяти\n");
		exit(0);
	}
	
	if (*list) {
		newNode->next = (*list)->next;
		(*list)->next = newNode;
	} else {
		newNode->next = newNode;
	}
	newNode->info = info;
	*list = newNode;
}

int LDel(List **list, unsigned int N) {
	if (!*list) return 1;
	List *prevPtr = *list, *ptr = NULL;
	
	for (int i = 0; i < N; i++) {
		prevPtr = prevPtr->next;
		if (prevPtr == *list) return 2;
	}
	
	ptr = prevPtr->next;
	prevPtr->next = ptr->next;
	if (ptr == *list) {
		if (ptr == prevPtr) {
			*list = NULL;
		} else {
			*list = prevPtr;
		}
	}
	free(ptr);
	return 0;
}

int LFind(List **list, unsigned int N, INFO_LIST *res) {
	if (!*list) return 1;
	List *prevPtr = *list, *ptr = NULL;
	
	for (int i = 0; i < N; i++) {
		prevPtr = prevPtr->next;
		if (prevPtr == *list) return 2;
	}
	*res = prevPtr->next->info;
	return 0;
}

int LSize(List **list) {
	List *ptr = *list;
	if (!ptr) return 0;
	for (int i = 1; 1; i++) {
		ptr = ptr->next;
		if (ptr == *list) return i;
	}
}

INFO_LIST *LToVector(List **list, int *size) {
	if (!(*size = LSize(list))) return NULL;
	INFO_LIST *vct = (INFO_LIST*) calloc(*size, sizeof(INFO_LIST));
	if (!vct) return NULL;
	List *ptr = *list;
	for (int i = 0; i < *size; i++) {
		ptr = ptr->next;
		vct[i] = ptr->info;	
	}
	return vct;
}
