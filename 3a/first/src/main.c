#include <stdlib.h>
#include <stdio.h>

#include "../include/listTable.h"
#include "../include/utilities.h"

int manager(ListTable *table) {
	int menu = 0, res = 0, release = 0;
	char *string = NULL;
	
	while (1) {
		printf("\nВыберите ID операции\n");
		printf("[1] - вставка элемента\n");
		printf("[2] - удаление элемента\n");
		printf("[3] - поиск элемента\n");
		printf("[4] - вывод содержимого в stdin\n");
		printf("[5] - импорт данных из файла\n");
		printf("Для завершения: 0/EOF\n");
		if (readInt(&menu, stdin) == -1) return 0;
		
		switch(menu) {
			case 1:
				char *key = NULL;
				
				printf("\nВведите ключ и значение\n");
				if (!(key = readLine(stdin, " \n"))) break;
				if (!(string = readLine(stdin, " \n"))) break;
				if (res = addlTable(table, key, string)) return res + 1;
				break;
				
			case 2:
				printf("\nВведите ключ и версию\n");
				printf("Для удаления всех версий - введите версию: 0\n");
				if (!(string = readLine(stdin, " \n"))) break;
				if (readInt(&release, stdin) == -1) break;
				removelTable(table, string, release);
				free(string);
				break;
				
			case 3:
				ListTable *newTable = NULL;
			
				printf("\nВведите ключ и версию\n");
				printf("Для поиска всех версий - введите версию: 0\n");
				if (!(string = readLine(stdin, " \n"))) break;
				if (readInt(&release, stdin) == -1) break;
				if (!(newTable = findlTable(table, string, release))) return 1;
				free(string);
				printlTable(newTable);
				clearlTable(newTable);
				break;
				
			case 4:
				printf("\n");
				printlTable(table);
				break;
			
			case 5:
				FILE *fl = NULL;
				
				printf("\nВведите путь к файлу\n");
				if (!(fl = openFile(stdin, "r"))) break;
				if (res = addFllTable(table, fl)) return res + 1;
				fclose(fl);
				break;
				
			case 0:
				return 0;
				
			default:
				printf("Ошибка ввода ID операции\n");
		}
	}
}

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