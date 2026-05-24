#include <stdio.h>

#include "../include/utilities.h"
#include "../include/hashTable.h"
#include "manager.h"

void errManager(int err) {
	switch(err) {
		case 1:
			printf("Не удалось выделить память под таблицу\n");
			break;
		
		default:
			printf("Неизвестный ID ошибки\n");
	}
}

int main() {
	int capacity = 0;
	printf("Введите размер хеш-таблицы:\n");
	if (readUInt(&capacity, stdin) == -1) return 0;
	HashTable *table = createHT(capacity);
	
	if (!table) {
		errManager(1);
		return 1;
	}
	
	int res = 0;
	if (res = manager(&table)) errManager(res);
	clearHT(table);
	return res;
}
