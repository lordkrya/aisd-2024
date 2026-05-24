#ifndef DEFENDER_QUEUE
#define DEFENDER_QUEUE

#define DATA_TYPE_QUEUE float
#define FORMAT_SPECIFIER_QUEUE "%f "


#ifdef LIST_QUEUE
typedef struct ItemQueue {
	DATA_TYPE_QUEUE data;
	struct ItemQueue *next;
} ItemQueue;

typedef struct HeadQueue {
	ItemQueue *head;
	ItemQueue *tail;
} HeadQueue;
#endif


#ifndef LIST_QUEUE
typedef struct HeadQueue {
	DATA_TYPE_QUEUE *arr;
	int head;
	int tail;
	int capacity;
	int size;
} HeadQueue;
#endif


// Выделить память под очередь
// Принимает: размер памяти выделяемой для очереди
// Возвращает: указатель на очередь
HeadQueue *newQueue(int n);

// Удалить очередь
// Принимает: указатель на очередь
void clearQueue(HeadQueue *queue);

// Добавить элемент в конце очереди
// Принимает: указатель на очередь, данные для записи
// Возвращает: код ошибки или 0 при успешном выполнении
// 	Ошибки: 1 - не удалось записать элемент из-за нехватки выделенной памяти
// 		2 - не удалось выделить память под новый элемент
int addQueue(HeadQueue *queue, DATA_TYPE_QUEUE data);

// Считать первый элемент очереди и затем удалить его
// Принимает: указатель на очередь, область памяти куда будет помещён результат
// Возвращет: код ошибки или 0 при успешном выполнении
// 	Ошибки: 1 - очередь пустая
int readQueue(HeadQueue *queue, DATA_TYPE_QUEUE *data);

// Вывести очередь в stdin
// Принимает: указатель на очередь
void printQueue(HeadQueue *queue);

#endif
