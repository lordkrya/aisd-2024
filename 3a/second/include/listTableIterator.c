#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "listTable.h"

ListTableIterator *createlTIterator(ListTable *table) {
	ListTableIterator *ptr = (ListTableIterator*) calloc(1, sizeof(ListTableIterator));
	ptr->table = table;
	return ptr;
}

void clearlTIterartor(ListTableIterator *ptr) {
	free(ptr);
}

int cmplTIterator(ListTableIterator *ptr1, ListTableIterator *ptr2) {
	if (ptr1 == ptr2) {
		return 1;
	}
	return 0;
}

int seeklTIterator(ListTableIterator *ptr, int relativePos, int resultPos) {
	if (relativePos > 1 || relativePos < -1) return 1;
	ListKeySpace *data = NULL;
	
	if (relativePos == 0) {
		if (ptr->data) {
			data = ptr->data;
		} else {
			return 3;
		}
	}
	if (relativePos == 1) {
		data = ptr->table->head;
	}
	if (relativePos == -1) {
		data = ptr->table->tail;
	}
	
	if (resultPos > 0) {
		for (int i = 0; i < resultPos; i++) {
			data = data->next;
			if (!data) {
				return 2;
			}
		}
	} else {
		for (int i = 0; i < -resultPos; i++) {
			data = data->prev;
			if (!data) {
				return 2;
			}
		}
	}
	ptr->data = data;
	return 0;
}


ListTableIterator *addlTIterator(ListTable *table, char *key, char *value) {
	ListTableIterator *iterator = createlTIterator(table);
	ListKeySpace *ptr = (ListKeySpace*) calloc(1, sizeof(ListKeySpace));
	if (!(ptr && iterator)) return NULL;
	
	ptr->key = key;
	ptr->release = lastlTable(table, key) + 1;
	ptr->value = value;
	
	if (table->head) {
		table->head->prev = ptr;
	} else {
		table->tail = ptr;
	}
	ptr->next = table->head;
	table->head = ptr;
	
	iterator->data = ptr;
	iterator->table = table;
	return iterator;
}

ListTableIterator *removelTIterator(ListTableIterator *iterator) {
	if (!iterator->data) return NULL;
	ListKeySpace *ptr = iterator->data;
	
	if (ptr->prev) {
		ptr->prev->next = ptr->next;
	} else {
		iterator->table->head = ptr->next;
	}
	if (ptr->next) {
		ptr->next->prev = ptr->prev;
	} else {
		iterator->table->tail = ptr->prev;
	}
	
	ListTableIterator *newIterator = createlTIterator(iterator->table);
	if (!newIterator) return NULL;
	newIterator->data = ptr->next;
	clearlKeySpace(ptr);
	return newIterator;
}

ListTableIterator *findlTIterator(ListTable *table, char *key, unsigned int release) {
	ListKeySpace *ptr = table->head;
	while (ptr) {
		if (!strcmp(ptr->key, key) && (release == 0 || release == ptr->release)) {
			ListTableIterator *iterator = createlTIterator(table);
			if (!iterator) return NULL;
			iterator->data = ptr;
			return iterator;
		}
		ptr = ptr->next;
	}
	return NULL;
}

void printlTIterator(ListTableIterator *iterator) {
	if (!iterator->data) {
		printf("Итератор никуда не указывает\n");
	} else {
		ListKeySpace *ptr = iterator->data;
		printf("Key / Release / Value\n");
		printf("%s, %u, %s\n", ptr->key, ptr->release, ptr->value);
	}
}

