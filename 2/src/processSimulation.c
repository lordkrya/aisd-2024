#include <stdlib.h>
#include <stdio.h>

#include "processSimulation.h"

MainKnot *newKnot(int n, int k) {
	MainKnot *knot = (MainKnot*) calloc(1, sizeof(MainKnot));
	if (!knot) return NULL;
	knot->knots = (SubKnot*) calloc(n, sizeof(SubKnot));
	if (!knot->knots) return NULL;

	for (int i = 0; i < n; i++) {
		knot->knots[i].input = newQueue(k);
		knot->knots[i].output = newQueue(k);
		knot->knots[i].keys = newQueue(k);
	}

	knot->n = n;
	knot->ID = 0;
	return knot;
}

void clearKnot(MainKnot* knot) {
	for (int i = 0; i < knot->n; i++) {
		clearQueue(knot->knots[i].input);
		clearQueue(knot->knots[i].output);
		clearQueue(knot->knots[i].keys);
	}
	free(knot->knots);
	free(knot);
}

void selectKnot(MainKnot* knot, int n) {
	knot->ID = n;
}

int addTaskKnot(MainKnot* knot, DATA_TYPE_SIMULATION data) {
	return addQueue(knot->knots[knot->ID].input, data);
}

int doTaskKnot(MainKnot* knot, DATA_TYPE_SIMULATION (*convert) (DATA_TYPE_SIMULATION)) {
	int res = 0;
	DATA_TYPE_SIMULATION data = 0;
	if (res = readQueue(knot->knots[knot->ID].input, &data)) return res + 1;
	if (res = addQueue(knot->knots[knot->ID].keys, data)) return res;
	return addQueue(knot->knots[knot->ID].output, convert(data));
}

int readTaskKnot(MainKnot* knot, DATA_TYPE_SIMULATION *data, DATA_TYPE_SIMULATION *key) {
	readQueue(knot->knots[knot->ID].output, data);
	return readQueue(knot->knots[knot->ID].keys, key);
}

void printKnot(MainKnot* knot) {
	printf("Выбранный ведомый узел %d/%d:\n", knot->ID, knot->n - 1);
	for (int i = 0; i < knot->n; i++) {
		printf("\t%d - узел:\n", i);
		printf("\t\tВходной поток: ");
		printQueue(knot->knots[i].input);
		printf("\t\tВыходной поток: ");
		printQueue(knot->knots[i].output);
	}
}

