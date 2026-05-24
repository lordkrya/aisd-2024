#include <stdlib.h>
#include <string.h>

#include "utilities.h"

UList *insertL(UList *list, UTILITIES_LIST info) {
	UList *old = NULL;
	if (old = findL(list, info)) return old;
	
	UList *ptr = (UList*) calloc(1, sizeof(UList));
	if (!ptr) return NULL;
	ptr->info = info;
	ptr->next = list;
	return ptr;
}

UList *popL(UList **list) {
	if (!list || !(*list)) return NULL;
	UList *old = *list;
	*list = (*list)->next;
	return old;
}

UList *checkL(UList *list) {
	static UList *ptr;
	UList *res;
	if (list) {
		res = list;
		ptr = list->next;
	} else {
		res = ptr;
		if (ptr) ptr = ptr->next;
	}
	return res;
}

UList *findL(UList *list, UTILITIES_LIST info) {
	while (list) {
		if (!memcmp(&(list->info), &info, sizeof(UTILITIES_LIST))) return list;
		list = list->next;
	}
	return NULL;
}

UList *customFindL(UList *list, UTILITIES_LIST info, int (*compare) (UTILITIES_LIST a, UTILITIES_LIST b)) {
	while (list) {
		if (!compare(list->info, info)) return list;
		list = list->next;
	}
	return NULL;
}

UList *findParentL(UList *list, UTILITIES_LIST info) {
	UList *ptr = NULL;
	while (list) {
		if (!memcmp(&(list->info), &info, sizeof(UTILITIES_LIST))) return ptr;
		ptr = list;
		list = list->next;
	}
	return NULL;
}

UTILITIES_LIST *getL(UList *list) {
	if (list) return &(list->info);
	return NULL;
}

UList *removeL(UList *list, UTILITIES_LIST info) {
	UList *prevPtr = findParentL(list, info), *ptr = NULL;
	if (prevPtr) {
		ptr = prevPtr->next;
		prevPtr->next = ptr->next;
		free(ptr);
	} else {
		if (!memcmp(&(list->info), &info, sizeof(UTILITIES_LIST))) {
			ptr = list->next;
			free(list);
			return ptr;
		}
	}
	return list;
}

void freeL(UList *list) {
	while (list) free(popL(&list));
}
