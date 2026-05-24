#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "utilities/utilities.h"
#include "graph.h"

void printG(Graph *graph) {
	UList *ptr = NULL;
	for (int i = 0; i < graph->size; i++) {
		printf("%s: ", graph->nodes[i].name);
		ptr = checkL(graph->nodes[i].list);
		while (ptr) {
			printf("%s ", ptr->info.toNode->name);
			ptr = checkL(NULL);
		}
		printf("\n");
	}
}

void changeNG(GNode *node, char *name) {
	if (node) {
		free(node->name);
		node->name = strdup(name);
	}
}

void changeEG(GEdge *edge, int score) {
	if (edge) edge->score = score;
}
