#include <stdlib.h>
#include <stdio.h>

#include "queue.h"

HeadQueue *newQueue(int n) {
	return (HeadQueue*) calloc(1, sizeof(HeadQueue));
}

void clearQueue(HeadQueue *queue) {
	ItemQueue *ptr = queue->head, *prevptr = NULL;
	while (ptr) {
		prevptr = ptr;
		ptr = ptr->next;
		free(prevptr);
	}
	free(queue);
}

int addQueue(HeadQueue *queue, DATA_TYPE_QUEUE data) {
	ItemQueue *item = (ItemQueue*) calloc(1, sizeof(ItemQueue));
	if (!item) return 2;
	
	item->data = data;
	item->next = NULL;
	if (queue->tail) {
		queue->tail->next = item;
		queue->tail = item;
	} else {
		queue->head = item;
		queue->tail = item;
	}
	return 0;
}

int readQueue(HeadQueue *queue, DATA_TYPE_QUEUE *data) {
	if (!queue->head) return 1;
	ItemQueue *head = queue->head;
	*data = head->data;
	if (head == queue->tail) {
		queue->tail = NULL;
	}
	queue->head = head->next;
	free(head);
	return 0;
}

void printQueue(HeadQueue *queue) {
	ItemQueue *ptr = queue->head;
	while (ptr) {
		printf(FORMAT_SPECIFIER_QUEUE, ptr->data);
		ptr = ptr->next;
	}
	printf("\n");
}

