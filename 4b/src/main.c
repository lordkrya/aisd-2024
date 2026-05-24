#include <stdlib.h>
#include <stdio.h>

#include "../include/LLRBTree.h"
#include "../include/utilities.h"
#include "manager.h"

int main() {
	int menu = 0, res = 0;
	printf("\nВыберите режим работы программы:\n\
[1] - Создание/Редактирование LLRB дерева\n\
[2] - Таймирование функций LLRB дерева\n\
Для завершения: 0/EOF\n");
	if (readInt(&menu, stdin) == -1) return -1;
	
	switch (menu) {
		case 1:
			LLRBTree *tree = LLRBTCreate();
			if (!tree) {
				printf("Не удалось выделить память под дерево\n");
				return 1;
			}
			
			res = manager(&tree);
			errManager(res);
			
			LLRBTFree(tree);
			return res;
		
		case 2:
			res = timeManager();
			errManager(res);
			return res;
		
		case 0:
			return 0;

		default:
			printf("Ошибка ввода ID режима работы\n");
			return 0;
	}
	return 0;
}
