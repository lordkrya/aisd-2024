#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "listTable.h"
#include "utilities.h"

ListTable *createlTable() {
	return (ListTable*) calloc(1, sizeof(ListTable));
}

void clearlKeySpace(ListKeySpace *ptr) {
	free(ptr->key);
	free(ptr->value);
	free(ptr);
}

void clearlTable(ListTable *table) {
	ListKeySpace *ptr = table->head, *prevPtr = NULL;
	while (ptr) {
		prevPtr = ptr;
		ptr = ptr->next;
		clearlKeySpace(prevPtr);
	}
	free(table);
}

int lastlTable(ListTable *table, char *key) {
	ListKeySpace *ptr = table->head;
	while (ptr) {
		if (!strcmp(ptr->key, key)) return ptr->release;
		ptr = ptr->next;
	}
	return 0;
}

int addlTable(ListTable *table, char *key, char *value) {
	ListKeySpace *ptr = (ListKeySpace*) calloc(1, sizeof(ListKeySpace));
	if (!ptr) return 1;
	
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
	return 0;
}

void removelTable(ListTable *table, char *key, unsigned int release) {
	ListKeySpace *ptr = table->head, *prevPtr = NULL;
	while (ptr) {
		if (!strcmp(ptr->key, key) && (release == 0 || release == ptr->release)) {
			if (!prevPtr) {
				prevPtr = ptr;
				ptr = ptr->next;
				if (ptr) ptr->prev = NULL;
				table->head = ptr;
				clearlKeySpace(prevPtr);
				prevPtr = NULL;
			} else {
				prevPtr->next=ptr->next;
				if (ptr->next) ptr->next->prev = prevPtr;
				clearlKeySpace(ptr);
				ptr = prevPtr->next;
			}
			if (release) break;
		} else {
			prevPtr = ptr;
			ptr = ptr->next;
		}
	}
}

ListTable *findlTable(ListTable *table, char *key, unsigned int release) {
	ListTable *newTable = createlTable();
	if (!newTable) return NULL;
	ListKeySpace *ptr = table->head;
	while (ptr) {
		if (!strcmp(ptr->key, key) && (release == 0 || release == ptr->release)) {
			if (addlTable(newTable, strdup(ptr->key), strdup(ptr->value))) return NULL;
			if (release) break;
		}
		ptr = ptr->next;
	}
	return newTable;
}

void printlTable(ListTable *table) {
	ListKeySpace *ptr = table->head;
	printf("Key / Release / Value\n");
	while (ptr) {
		printf("%s, %u, %s\n", ptr->key, ptr->release, ptr->value);
		ptr = ptr->next;
	}
}

int addFllTable(ListTable *table, FILE *fl) {
	char *data = NULL, *key = NULL, *value = NULL;
	while (data = readLine(fl, "\n")) {
		key = strtok(data, " ");
		if (!(value = strtok(NULL, " "))) {
			free(data);
			continue;
		}
		if (addlTable(table, strdup(key), strdup(value))) return 1;
		free(data);
	}
}
