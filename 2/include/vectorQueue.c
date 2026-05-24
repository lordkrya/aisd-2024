#include <stdlib.h>
#include <stdio.h>

#include "queue.h"

HeadQueue *newQueue(int n) {
	HeadQueue* queue = (HeadQueue*) calloc(1, sizeof(HeadQueue));
	if (!queue) return NULL;
	queue->capacity = n;
	queue->arr = (DATA_TYPE_QUEUE*) calloc(n, sizeof(DATA_TYPE_QUEUE));
	if (!queue->arr) return NULL;
	return queue;
}

void clearQueue(HeadQueue *queue) {
	free(queue->arr);
	free(queue);
}

int addQueue(HeadQueue *queue, DATA_TYPE_QUEUE data) {
	if (queue->capacity == queue->size) return 1;
	queue->arr[queue->tail] = data;
	queue->size++;
	queue->tail = (queue->tail + 1) % queue->capacity;
	return 0;
}

int readQueue(HeadQueue *queue, DATA_TYPE_QUEUE *data) {
	if (!queue->size) return 1;
	*data = queue->arr[queue->head];
	queue->size--;
	queue->head = (queue->head + 1) % queue->capacity;
	return 0;
}

void printQueue(HeadQueue *queue) {
	for (int i = 0; i < queue->size; i++) {
		printf(FORMAT_SPECIFIER_QUEUE, queue->arr[(queue->head + i) % queue->capacity]);
	}
	printf("\n");
}

