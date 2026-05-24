#include <stdlib.h>
#include <stdio.h>

#include "../include/listTable.h"
#include "../include/utilities.h"
#include "manager.h"

int manager(ListTable *table) {
	ListTableIterator *iterator = createlTIterator(table);
	
	int menu = 0, res = 0;
	int release = 0;
	char *string = NULL, *key = NULL;
	
	while (1) {
		printf("\nВыберите ID операции\n");
		printf("[1] - вставка элемента\n");
		printf("[2] - удаление элемента\n");
		printf("[3] - поиск элемента\n");
		printf("[4] - вывод содержимого в stdin\n");
		printf("[5] - импорт данных из файла\n");
		printf("Для работы с итератором:\n");
		printf("[6] - изменить положение итератора\n");
		printf("[7] - вставка элемента со смещением итератора\n");
		printf("[8] - удаление элемента со смещением итератора\n");
		printf("[9] - поиск элемента со смещением итератора\n");
		printf("[10] - вывод элемента на который указывает итератор\n");
		printf("Для завершения: 0/EOF\n");
		if (readInt(&menu, stdin) == -1) {
			clearlTIterartor(iterator);
			return 0;
		}
		
		switch(menu) {
			case 1:
				printf("\nВведите ключ и значение\n");
				if (!(key = readLine(stdin, " \n"))) break;
				if (!(string = readLine(stdin, " \n"))) break;
				if (res = addlTable(table, key, string)) return 2;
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
				if (res = addFllTable(table, fl)) return 2;
				fclose(fl);
				break;
				
			case 6:
				int relativePos = 0, resultPos = 0;
				printf("\nВведите относительное смещение и действительное\n");
				printf("Относительно смещение: 1 - начало таблицы, 0 - относительно нынешного положения, -1 - конец таблицы\n");
				if (readInt(&relativePos, stdin) == -1) break;
				if (readInt(&resultPos, stdin) == -1) break;
				if (res = seeklTIterator(iterator, relativePos, resultPos)) printf("Ошибка смещения итератора\n");
				break;
				
			case 7:
				printf("\nВведите ключ и значение\n");
				if (!(key = readLine(stdin, " \n"))) break;
				if (!(string = readLine(stdin, " \n"))) break;
				clearlTIterartor(iterator);
				if (!(iterator = addlTIterator(table, key, string))) return 2;
				break;
				
			case 8:
				ListTableIterator *newIterator = NULL;
				if (!(newIterator = removelTIterator(iterator))) {
					printf("Ошибка удаления элемента\n");
				} else {
					clearlTIterartor(iterator);
					iterator = newIterator;
				}
				break;
				
			case 9:
				printf("\nВведите ключ и версию\n");
				printf("Для поиска последней версии - введите версию: 0\n");
				if (!(string = readLine(stdin, " \n"))) break;
				if (readInt(&release, stdin) == -1) break;
				clearlTIterartor(iterator);
				if (!(iterator = findlTIterator(table, string, release))) printf("Ошибка поиска элемента\n");
				free(string);
				break;
				
			case 10:
				printf("\n");
				printlTIterator(iterator);
				break;
				
			case 0:
				clearlTIterartor(iterator);
				return 0;
				
			default:
				printf("Ошибка ввода ID операции\n");
		}
	}
}
