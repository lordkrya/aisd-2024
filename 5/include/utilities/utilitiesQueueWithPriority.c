#include <stdlib.h>

#include "utilities.h"

UHeadQueueWP *createQWP(unsigned int capacity) {
	UHeadQueueWP *queue = (UHeadQueueWP*) calloc(1, sizeof(UHeadQueueWP));
	if (!queue) return NULL;
	queue->arr = (UQueueWP*) calloc(capacity, sizeof(UQueueWP));
	if (!queue->arr) return NULL;
	queue->capacity = capacity;
	return queue;
}

void freeQWP(UHeadQueueWP *queue) {
	free(queue->arr);
	free(queue);
}

void minHeapify(UHeadQueueWP *queue, int i) {
	UQueueWP *l = NULL, *r = NULL, *min = NULL;
	if (i*2 <= queue->size) l = &(queue->arr[i*2]);
	if (i*2+1 <= queue->size) r = &(queue->arr[i*2+1]);
	min = &(queue->arr[i]);
	

	if (l && *(min->weight) > *(l->weight)) min = l;
	if (r && *(min->weight) > *(r->weight)) min = r;
	
	if (min == r || min == l) {
		UQueueWP a = queue->arr[i];
		queue->arr[i] = *min;
		*min = a;

		minHeapify(queue, min - queue->arr + 1);
	}
}

int isEmptyQWP(UHeadQueueWP *queue) {
	if (!queue->size) return 1;
	return 0;
}


int insertQ(UHeadQueueWP *queue, UTILITIES_QUEUE_WITH_PRIORITIES info, int *weight) {
	if (queue->size >= queue->capacity) return 1;
	UQueueWP *new = &(queue->arr[queue->size]);
	new->info = info;
	int max = INT_MAX_;
	new->weight = &max;
	queue->size += 1;
	increaseKey(queue, queue->size - 1, weight);
	return 0;
}

UTILITIES_QUEUE_WITH_PRIORITIES minimumQ(UHeadQueueWP *queue) {
	if (queue->size <= 0) return NULL;
	return queue->arr[0].info;
}

UTILITIES_QUEUE_WITH_PRIORITIES extractMin(UHeadQueueWP *queue) {
	if (queue->size <= 0) return NULL;
	UTILITIES_QUEUE_WITH_PRIORITIES res = queue->arr[0].info;
	queue->size -= 1;
	queue->arr[0] = queue->arr[queue->size];
	minHeapify(queue, 1);
	return res;
}

int increaseKey(UHeadQueueWP *queue, int i, int *newWeight) {
	if (*newWeight >= *(queue->arr[i].weight)) return 1;
	queue->arr[i].weight = newWeight;
	while (i > 1 || *(queue->arr[i/2].weight) > *(queue->arr[i].weight)) {
		UQueueWP a = queue->arr[i/2];
		queue->arr[i/2] = queue->arr[i];
		queue->arr[i] = a;
		i = i / 2;
	}
	return 0;
}
