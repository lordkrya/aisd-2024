#include <stdlib.h>
#include <string.h>

#include "utilities/utilitiesStack.c"
#include "utilities/utilitiesQueueWithPriority.c"
#include "graph.h"

GNode **parsingG(Graph *graph, GNode *node) {
	GNode **result = (GNode**) calloc(graph->size + 1, sizeof(GNode*));
	if (!result) return NULL;
	int count = 0;
	char color[graph->size];
	memset(&color, 0, sizeof(char) * graph->size);
	
	UStack *stack = NULL;
	UList *list = NULL;
	GEdge *edge;
	GNode *newNode;
	
	color[node - graph->nodes] = 1;
	result[count] = node;
	count += 1;
	while (node) {
		list = checkL(node->list);
		while (list) {
			edge = &(list->info);
			newNode = edge->toNode;
			if (color[newNode - graph->nodes] == 0 && edge->score >= 0) {
				color[newNode - graph->nodes] = 1;
				result[count] = newNode;
				count += 1;
				stack = insertS(stack, newNode);
			} 
			list = checkL(NULL);
		}
		stack = popS(stack, &node);
	}
	result = (GNode**) realloc(result, (count + 1) * sizeof(GNode*));
	return result;
}

void printParsingG(GNode **res) {
	printf("Подграф состоит из:\n");
	for (int i = 0; res[i]; i++) printf("%s ", res[i]->name);
	printf("\n");
}


GNode **dijkstra(Graph *graph, GNode *from, GNode *to) {
	GNode **prev = (GNode**) calloc(graph->size, sizeof(GNode*));
	if (!prev) return NULL;
	int *d = (int*) calloc(graph->size, sizeof(int));
	if (!d) return NULL;
	UHeadQueueWP *queue = createQWP(graph->size);
	if (!queue) return NULL;
	
	for (int i = 0; i < graph->size; i++) {
		d[i] = INT_MAX_;
	}
	
	GNode *start = graph->nodes, *node = NULL, *newNode = NULL;
	d[from - start] = 0;
	insertQ(queue, from, &(d[from - start]));
	
	UList *list = NULL;
	while (!isEmptyQWP(queue)) {
		node = extractMin(queue);
		list = checkL(node->list);
		while (list) {
			newNode = getL(list)->toNode;
			if (getL(list)->score > 0 && d[newNode - start] > d[node - start] + 1) {
				if (d[newNode - start] == INT_MAX_) {
					d[newNode - start] = d[node - start] + 1;
					insertQ(queue, newNode, &(d[newNode - start]));
				} else {
					d[newNode - start] = d[node - start] + 1;
				}
				prev[newNode - start] = node;
				if (newNode == to) {
					free(d);
					freeQWP(queue);
					return prev;
				}
			}
			list = checkL(NULL);
		}
	}
	free(d);
	free(prev);
	freeQWP(queue);
	return NULL;
}

void printDijkstraG(Graph *graph, GNode **res, GNode *from, GNode *to) {
	if (res) {
		printf("Полученный путь состоит из:\n");
		GNode *start = graph->nodes;
		int index = to - start;
		
		while (res[index]) {
			printf("%s <- ", start[index].name);
			index = res[index] - start;
		}
		printf("%s\n", start[index].name);
	} else {
		printf("Путь не найден\n");
	}
}


GNode ***fullParsingG(Graph *graph) {
	GNode ***result = (GNode***) calloc(graph->size, sizeof(**result));
	if (!result) return NULL;
	int count = 0;
	char color[graph->size];
	memset(&color, 0, sizeof(char) * graph->size);
	GNode *start = graph->nodes;
	GNode **under = NULL;
	
	for (int i = 0; i < graph->size; i++) {
		if (color[i] == 0) {
			if (!(under = parsingG(graph, &(graph->nodes[i])))) return NULL;
			for (int j = 0; under[j]; j++) color[under[j] - start] = 1;
			result[count] = under;
			count += 1;
		}
	}
	result = (GNode***) realloc(result, sizeof(**result) * (count + 1));
	return result;
}

void printFullParsingG(GNode ***res) {
	printf("Все сильные компоненты связанности:\n");
	for (int i = 0; res[i]; i++) {
		printParsingG(res[i]);
		free(res[i]);
	}
	free(res);
}
