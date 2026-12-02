#include "stdio.h"
#include "stdlib.h"

typedef struct {
	int* data;
	int capacity;
	int size;
	int start;
} Queue;

Queue* create_queue(const int capacity);
int enqueue(Queue* queue, const int val);
int dequeue(Queue* queue, int* val);
int peek(const Queue* queue, int* val);
int is_empty(const Queue* queue);
int size(const Queue* queue);
void show(const Queue* queue);
int destroy(Queue** queue);

int main() {
	Queue* queue = create_queue(5);
	if (queue == NULL) return 1;

	printf("Enqueue:\n");
	printf("%d\n", enqueue(queue, 10));
	printf("%d\n", enqueue(queue, 20));
	printf("%d\n", enqueue(queue, 30));
	printf("%d\n", enqueue(queue, 40));
	printf("%d\n", enqueue(queue, 50));
	printf("%d\n", enqueue(queue, 60));

	printf("\nFila:\n");
	show(queue);

	printf("\nPeek:\n");
	int val;
	if (peek(queue, &val)) printf("%d\n", val);

	printf("\nDequeue:\n");
	if (dequeue(queue, &val)) printf("%d\n", val);
	if (dequeue(queue, &val)) printf("%d\n", val);

	printf("\nSize: %d\n", size(queue));
	printf("Empty: %d\n", is_empty(queue));

	printf("\nEnqueue novamente:\n");
	printf("%d\n", enqueue(queue, 60));
	printf("%d\n", enqueue(queue, 70));

	printf("\nFila:\n");
	show(queue);

	printf("\nRemovendo todos os elementos:\n");
	while (!is_empty(queue)) {
		if (dequeue(queue, &val)) printf("%d\n", val);
	}

	printf("\nEmpty: %d\n", is_empty(queue));

	printf("\nDestroy: %d\n", destroy(&queue));
	printf("Queue: %p\n", (void*)queue);

	return 0;
}

Queue* create_queue(const int capacity) {
	if (capacity <= 0) return NULL;

	Queue* queue = malloc(sizeof(*queue));
	if (queue == NULL) return NULL;

	queue->start = 0;
	queue->capacity = capacity;
	queue->size = 0;

	queue->data = malloc(sizeof(*queue->data) * capacity);
	if (queue->data == NULL) {
		free(queue);
		return NULL;
	}

	return queue;
}

int enqueue(Queue* queue, const int val) {
	if (queue == NULL || queue->capacity == queue->size) return 0;

	int insertion_index = (queue->start + queue->size) % queue->capacity;
	queue->data[insertion_index] = val;

	(queue->size)++;
	return 1;
}

int dequeue(Queue* queue, int* val) {
	if (queue == NULL || val == NULL || queue->size == 0) return 0;

	*val = queue->data[queue->start];
	queue->start = (queue->start + 1) % queue->capacity;
	(queue->size)--;

	return 1;
}

int peek(const Queue* queue, int* val) {
	if (queue == NULL || val == NULL || queue->size == 0) return 0;

	*val = queue->data[queue->start];
	return 1;
}

int is_empty(const Queue* queue) {
	if (queue == NULL) return -1;
	return queue->size == 0;
}

int size(const Queue* queue) {
	if (queue == NULL) return -1;
	return queue->size;
}

void show(const Queue* queue) {
	if (queue == NULL) return;

	for (int i = 0; i < queue->size - 1; i++) {
		int index = (queue->start + i) % queue->capacity;
		printf("%d <- ", queue->data[index]);
	}
	puts("INICIO");
}

int destroy(Queue** queue) {
	if (queue == NULL || *queue == NULL) return 0;

	free((*queue)->data);
	free(*queue);
	*queue = NULL;
	return 1;
}
