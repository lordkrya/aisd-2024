#include <stdio.h>

#include "../include/listTable.h"
#include "manager.h"

void errManager(int error) {
	switch(error) {
		case 1:
			printf("Не удалось выделить память под новую таблицу\n");
			break;
			
		case 2:
			printf("Не удалось выделить память под новый элемент\n");
			break;
	}
}

int main() {
	ListTable *table = NULL;
	int res = 0;
	if (!(table = createlTable())) {
		errManager(1);
		return 1;
	}
	
	if (res = manager(table)) {
		errManager(res);
		return res;
	}
	
	clearlTable(table);
	return 0;
}