#include <stdlib.h>
#include <stdio.h>

#include "../include/utilities/utilities.h"
#include "../include/graph.h"
#include "manager.h"

int main() {
	int res = 0;
	Graph *graph = createG();
	if (!graph) {
		printf("Не удалось выделить память под дерево\n");
		return 1;
	}

	res = manager(&graph);
	errManager(res);

	freeG(graph);
	return res;
}


/*Тесты:
int main() {
	Graph *graph = createG();
	GNode *node1 = NULL, *node2 = NULL, *node3 = NULL, *node4 = NULL, *node5 = NULL;
	GEdge *edge = NULL;
	
	node1 = insertNG(graph, "1");
	node2 = insertNG(graph, "2");
	insertEG(graph, node1, node2, 1);
	
	node3 = insertNG(graph, "3");
	insertEG(graph, node3, node1, 2);
	
	node4 = insertNG(graph, "4");
	node5 = insertNG(graph, "5");
	insertEG(graph, node1, node4, 3);
	insertEG(graph, node4, node5, 4);
	insertEG(graph, node4, node3, 5);
	insertEG(graph, node5, node3, 6);
	edge = insertEG(graph, node4, node2, 7);

	GNode **res = parsingG(graph, node1);
	//printParsingG(res);
	free(res);
	
	res = dijkstra(graph, node1, node5);
	printDijkstraG(graph, res, node1, node5);
	free(res);

	printG(graph);

	freeG(graph);
}
*/