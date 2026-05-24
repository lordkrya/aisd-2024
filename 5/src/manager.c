#include <stdlib.h>
#include <stdio.h>

#include "../include/utilities/utilities.h"
#include "../include/graph.h"
#include "manager.h"


void errManager(int err) {
	switch(err) {
		case 1:
			printf("Не удалось выделить память под граф\n");
			break;
		
		case 2:
			printf("Не удалось выделить память под вершину\n");
			break;
		
		case 0:
			break;
		
		default:
			printf("Неизвестный ID ошибки\n");
	}
}

int addMN(Graph *graph) {
	char *name = NULL;
	if (!(name = readLine(stdin, " \n"))) return -1;
	insertNG(graph, name);
	free(name);
	return 0;
}

int addME(Graph *graph) {
	char *name1 = NULL, *name2 = NULL;
	int score = 0;
	if (!(name1 = readLine(stdin, " \n"))) return -1;
	if (!(name2 = readLine(stdin, " \n"))) return -1;
	if (readUInt(&score, stdin) == -1) return -1;
	insertEG(graph, findNG(graph, name1), findNG(graph, name2), score);
	free(name1);
	free(name2);
	return 0;
}

int delMN(Graph *graph) {
	char *name = NULL;
	if (!(name = readLine(stdin, " \n"))) return -1;
	removeNG(graph, findNG(graph, name));
	free(name);
	return 0;
}

int delME(Graph *graph) {
	char *name1 = NULL, *name2 = NULL;
	if (!(name1 = readLine(stdin, " \n"))) return -1;
	if (!(name2 = readLine(stdin, " \n"))) return -1;
	removeEG(graph, findEG(graph, findNG(graph, name1), findNG(graph, name2)));
	free(name1);
	free(name2);
	return 0;
}

int changeMN(Graph *graph) {
	char *name1 = NULL, *name2 = NULL;
	if (!(name1 = readLine(stdin, " \n"))) return -1;
	if (!(name2 = readLine(stdin, " \n"))) return -1;
	changeNG(findNG(graph, name1), name2);
	free(name1);
	free(name2);
	return 0;
}

int changeME(Graph *graph) {
	char *name1 = NULL, *name2 = NULL;
	int score = 0;
	if (!(name1 = readLine(stdin, " \n"))) return -1;
	if (!(name2 = readLine(stdin, " \n"))) return -1;
	if (readInt(&score, stdin) == -1) return -1;
	changeEG(findEG(graph, findNG(graph, name1), findNG(graph, name2)), score);
	free(name1);
	free(name2);
	return 0;
}

int parsingM(Graph *graph) {
	char *name = NULL;
	if (!(name = readLine(stdin, " \n"))) return -1;
	GNode **res = parsingG(graph, findNG(graph, name));
	printParsingG(res);
	free(res);
	free(name);
	return 0;
}

int findM(Graph *graph) {
	char *name1 = NULL, *name2 = NULL;
	if (!(name1 = readLine(stdin, " \n"))) return -1;
	if (!(name2 = readLine(stdin, " \n"))) return -1;
	GNode **res = dijkstra(graph, findNG(graph, name1), findNG(graph, name2));
	printDijkstraG(graph, res, findNG(graph, name1), findNG(graph, name2));
	free(res);
	free(name1);
	free(name2);
	return 0;
}

int manager(Graph **graph) {
	int menu = 0, res = 0;
	while (1) {
		printf("\nВыберите ID операции:\n\
[1] - Добавление вершины\n\
[2] - Добавление ребра\n\
[3] - Удаление вершины\n\
[4] - Удаление ребра\n\
[5] - Изменение данных вершины\n\
[6] - Изменение данных ребра\n\
[7] - Вывод графа в виде списков смежности\n\
[8] - Графический вывод графа в graph.png\n\
[9] - Обход графа (Выделение подграфа с положительными рёбрами)\n\
[10] - Поиск кратчайшего пути между двумя вершинами\n\
[11] - Разбиение на сильные компоненты связанности\n\
[12] - Пересоздать граф\n\
Для завершения: 0/EOF\n");
		if (readInt(&menu, stdin) == -1) return 0;
		
		switch(menu) {
			case 1:
				printf("Вставка|Введите ключ вершины\n");
				res = addMN(*graph);
				if (res > 0) return res;
				break;
				
			case 2:
				printf("Вставка|Введите 2 ключа вершин и целое значение\n");
				addME(*graph);
				break;
			
			case 3:
				printf("Удаление|Введите ключ вершины\n");
				delMN(*graph);
				break;
			
			case 4:
				printf("Удаление|Введите 2 ключа вершин\n");
				delME(*graph);
				break;
			
			case 5:
				printf("Изменение|Введите старый ключ вершины и новый\n");
				changeMN(*graph);
				break;
				
			case 6:
				printf("Изменение|Введите 2 ключа вершин и новое целое значение ребра\n");
				changeME(*graph);
				break;
				
			case 7:
				printf("\n--- Граф ---\n");
				printG(*graph);
				printf("--------------\n");
				break;
				
			case 8:
				renderG(*graph);
				break;
				
			case 9:
				printf("Обход|Введите имя вершины\n");
				parsingM(*graph);
				break;
			
			case 10:
				printf("Поиск пути|Введите 2 ключа вершин\n");
				findM(*graph);
				break;
			
			case 11:
				printFullParsingG(fullParsingG(*graph));
				break;
			
			case 12:
				freeG(*graph);
				*graph = createG();
				if (!(*graph)) return 1;
				break;
				
			case 0:
				return 0;
				
			default:
				printf("Ошибка ввода ID операции\n");
		}
	}
}