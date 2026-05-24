#include <stdio.h>

#include "../include/utilities.h"
#include "../include/hashTable.h"
#include "manager.h"

void errManager(int err) {
	switch(err) {
		case 1:
			printf("Не удалось выделить память под новую таблицу\n");
			break;
		
		default:
			printf("Неизвестный ID ошибки\n");
	}
}

int main() {
	HashTable *table = createHT(START_CAPACITY);
	if (!table) {
		errManager(1);
		return 1;
	}
	
	int res = 0;
	if (res = manager(&table)) errManager(res);
	clearHT(table);
	return res;
}
