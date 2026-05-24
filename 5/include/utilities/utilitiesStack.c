#include <stdlib.h>

#include "utilities.h"

UStack *insertS(UStack *list, UTILITIES_STACK info) {
	UStack *ptr = (UStack*) calloc(1, sizeof(UStack));
	if (!ptr) return NULL;
	ptr->info = info;
	ptr->next = list;
	return ptr;
}

UStack *popS(UStack *list, UTILITIES_STACK *info) {
	if (!list) {
		*info = NULL;
		return NULL;
	}
	UStack *ptr = list->next;
	*info = list->info;
	free(list);
	return ptr;
}
