#include <stdio.h>

#include "../include/utilities.h"
#include "../include/hashTable.h"


int addM(HashTable **table) {
	unsigned int key = 0, info = 0;
	printf("Введите ключ и значение элемента\n");
	if (readUInt(&key, stdin) == -1) return -1;
	if (readUInt(&info, stdin) == -1) return -1;
	switch(addHT(table, key, info)) {
		case 1:
			printf("Данный ключ уже используется в таблице\n");
			break;
		case 2:
			return 1;
	}
	return 0;
}

int removeM(HashTable *table) {
	unsigned int key = 0;
	printf("Введите ключ\n");
	if (readUInt(&key, stdin) == -1) return -1;
	if (removeHT(table, key)) printf("Элемент не найден\n");
	return 0;
}

int findM(HashTable *table) {
	unsigned int key = 0;
	HashKeySpace *ks = 0;
	printf("Введите ключ\n");
	if (readUInt(&key, stdin) == -1) return -1;
	if (ks = findHT(table, key)) {
		printf("Key / Info\n");
		printHKS(ks);
	} else {
		printf("Элемент не найден\n");
	}
	return 0;
}

int importM(HashTable **table) {
	FILE *fl = NULL;
	int capacity = 0;
	printf("Введите имя файла (Импорт):\n");
	if (!(fl = openFile(stdin, "r"))) return -1;
	if (capacity = readHT(table, fl)) printf("Ошибка чтения из файла\nПрервите работу программы или попробуйте снова\n");
	fclose(fl);
	return 0;
}

int exportM(HashTable *table) {
	FILE *fl = NULL;
	printf("Введите имя файла (Экспорт):\n");
	if (!(fl = openFile(stdin, "w"))) return -1;
	if (writeHT(table, fl)) printf("Ошибка записи в файл\nПопробуйте снова\n");
	fclose(fl);
	return 0;
}


int manager(HashTable **table) {
	int menu = 0;
	while (1) {
		printf("\nВыберите ID операции:\n");
		printf("[1] - Добавление элемента\n");
		printf("[2] - Удаление элемента\n");
		printf("[3] - Поиск элемента\n");
		printf("[4] - Вывод содержимого\n");
		printf("[5] - Вывод всего содержимого\n");
		printf("[6] - Импорт из bin файла\n");
		printf("[7] - Экспорт в bin файл\n");
		printf("[8] - Переинициализировать\n");
		printf("Для завершения: 0/EOF\n");
		if (readInt(&menu, stdin) == -1) return 0;
		
		switch(menu) {
			case 1:
				if (addM(table) == 1) return 1;
				break;
				
			case 2:
				removeM(*table);
				break;
				
			case 3:
				findM(*table);
				break;
				
			case 4:
				printHT(*table);
				break;
				
			case 5:
				printHTAll(*table);
				break;
			
			case 6:
				importM(table);
				break;
				
			case 7:
				exportM(*table);
				break;
				
			case 8:
				unsigned int capacity = getCapacity(*table);
				clearHT(*table);
				*table = createHT(capacity);
				if (!table) return 1;
				break;
				
			case 0:
				return 0;
				
			default:
				printf("Ошибка ввода ID операции\n");
		}
	}
}
