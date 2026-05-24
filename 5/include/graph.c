#include <stdlib.h>
#include <string.h>

#include "utilities/utilitiesList.c"
#include "graph.h"

Graph *createG() {
	Graph *newGraph = (Graph*) calloc(1, sizeof(Graph));
	if (!newGraph) return NULL;
	newGraph->nodes = (GNode*) calloc(CAPACITY_INITIALY, sizeof(GNode));
	if (!(newGraph->nodes)) return NULL;
	newGraph->capacity = CAPACITY_INITIALY;
	return newGraph;
}

void freeG(Graph *graph) {
	GNode node;
	for (int i = 0; i < graph->size; i++) {
		node = graph->nodes[i];
		free(node.name);
		freeL(node.list);
	}
	free(graph->nodes);
	free(graph);
}


GNode *insertNG(Graph *graph, char *name) {
	if (graph->size >= graph->capacity) {
		graph->capacity *= 2;
		graph->nodes = (GNode*) realloc(graph->nodes, graph->capacity * sizeof(GNode));
	}

	GNode *node = &(graph->nodes[graph->size]);
	node->name = strdup(name);
	graph->size += 1;
	return node;
}

GEdge *insertEG(Graph *graph, GNode *first, GNode *second, int score) {
	GEdge edge, *newEdge = NULL;
	memset(&edge, 0, sizeof(GEdge));
	
	edge.fromNode = first;
	edge.toNode = second;
	edge.score = score;
	if (!(newEdge = getL(first->list = insertL(first->list, edge)))) return NULL;

	edge.fromNode = second;
	edge.toNode = first;
	if (!(second->list = insertL(second->list, edge))) return NULL;
	return newEdge;
}

GNode *findNG(Graph *graph, char *name) {
	for (int i = 0; i < graph->size; i++) {
		if (!strcmp(graph->nodes[i].name, name)) return &(graph->nodes[i]);
	}
	return NULL;
}

int compareEdge(GEdge a, GEdge b) {
	if (a.fromNode == b.fromNode && a.toNode == b.toNode) return 0;
	return 1;
}

GEdge *findEG(Graph *graph, GNode *first, GNode *second) {
	GEdge edge;
	memset(&edge, 0, sizeof(GEdge));
	edge.fromNode = first;
	edge.toNode = second;
	return getL(customFindL(first->list, edge, compareEdge));
}

void removeNG(Graph *graph, GNode *node) {
	if (node) {
		GEdge *edge = NULL;
		GNode *first = NULL;
		UList *list = checkL(node->list), *newList = NULL;
		while(list) {
			removeEG(graph, &(list->info));
			list = checkL(NULL);
		}

		free(node->name);
		*node = graph->nodes[graph->size - 1];
		graph->size -= 1;
		
		list = checkL(node->list);
		while (list) {
			first = list->info.toNode;
			list->info.toNode = list->info.fromNode;
			list->info.fromNode = first;
			
			newList = findL(first->list, list->info);
			newList->info.toNode = node;
			
			list->info.toNode = list->info.fromNode;
			list->info.fromNode = node;
			list = checkL(NULL);
		}
	}
}

void removeEG(Graph *graph, GEdge *edge) {
	if (edge) {
		GEdge oldEdge = *edge;
		GNode *first = oldEdge.fromNode;
		GNode *second = oldEdge.toNode;
		first->list = removeL(first->list, oldEdge);
		
		oldEdge.fromNode = second;
		oldEdge.toNode = first;
		second->list = removeL(second->list, oldEdge);
	}
}
