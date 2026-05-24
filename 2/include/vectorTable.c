#include <stdlib.h>
#include <stdio.h>

#include "vectorTable.h"

HeadVectorTable *newvTable(int n) {
	HeadVectorTable *table = (HeadVectorTable*) calloc(1, sizeof(HeadVectorTable));
	if (!table) return NULL;
	table->head = (VectorTable*) calloc(n, sizeof(VectorTable));
	if (!table->head) return NULL;
	table->n = n;
	table->end = 0;
	return table;
}

void clearvTable(HeadVectorTable *table) {
	free(table->head);
	free(table);
}

int addvTable(HeadVectorTable *table, DATA_TYPE_TABLE key, DATA_TYPE_TABLE data) {
	if (table->end >= table->n) {
		table->n *= 2;
		table->head = (VectorTable*) realloc(table->head, table->n * sizeof(VectorTable));
	}
	if (!table->head) return 1;

	table->head[table->end].key = key;
	table->head[table->end].data = data;
	table->end++;
	return 0;
}

int compare(const void *x1, const void *x2) {
	return (int) (((VectorTable*)x1)->key - ((VectorTable*)x2)->key) ;
}

void sortKeyvTable(HeadVectorTable *table) {
	qsort(table->head, table->end, sizeof(VectorTable), compare);
}

void printvTable(HeadVectorTable *table) {
	printf("Количество элементов: %d/%d\n", table->end, table->n);
	printf("\tКлюч/Значение");
	for (int i = 0; i < table->end; i++) {
		printf("\n\t");
		printf(FORMAT_SPECIFIER_TABLE, table->head[i].key);
		printf("/");
		printf(FORMAT_SPECIFIER_TABLE, table->head[i].data);
	}
	printf("\n");
}

