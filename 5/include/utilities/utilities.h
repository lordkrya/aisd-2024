#ifndef DEFENDER_UTILITIES
#define DEFENDER_UTILITIES

#include <stdio.h>

#include "../graph.h"

#define UTILITIES_LIST GEdge
#define UTILITIES_STACK GNode*
#define UTILITIES_QUEUE_WITH_PRIORITIES GNode*

#ifdef UTILITIES_LIST
// Струтура односвязанного нециклического списка
// Поля: info - информационное поле; не допускается использование в структуре динамечски выделенных блоков памяти; при использовании указателей внутри структуры убедитесь, что все байты инициализированны
//		next - указатель на следующий элемент списка
typedef struct List {
	UTILITIES_LIST info;
	struct List *next;
} UList;

// Добавление в список/создание списка
// Принимает: *list - указатель на список
//		info - данные, тип должен быть объявлен
// Возвращает: указатель на вершину списка
//		NULL при ошибки
UList *insertL(UList *list, UTILITIES_LIST info);

// Считывание верхнего элемента списка, а после его удаления
// Принимает: *list - указатель на список
// Возвращает: указатель на стичанную вершину
//		NULL при ошибки
UList *popL(UList **list);

// Считывание элементов поочерёдно
// Принимает: *list - указатель на список для того, чтобы задать начало "очереди"
// Возвращает: указатель на элемент
//		NULL при достижении конца "очереди"
UList *checkL(UList *list);

// Поиск в списке элемента с полем info
// Принимает: *list - указатель на список
//		info - поле элемента, которого необходимо найти
// Возвращает: указатель на искомый элемент
//		NULL при отсутствии элемента
UList *findL(UList *list, UTILITIES_LIST info);

// Поиск в списке элемента с полем info
// Принимает: *list - указатель на список
//		info - поле элемента, которого необходимо найти
// Возвращает: указатель на искомый элемент
//		NULL при отсутствии элемента
UList *customFindL(UList *list, UTILITIES_LIST info, int (*compare) (UTILITIES_LIST a, UTILITIES_LIST b));

// Получение поля info
// Принимает: *list - указатель на элемент
// Возвращает: указатель поле info
UTILITIES_LIST *getL(UList *list);

// Удаление из списка элемента с полем info
// Принимает: *list - указатель на список
//		info - поле элемента, которого необходимо удалить
// Возвращает: указатель на вершину списка
//		NULL при отсутствии элемента
UList *removeL(UList *list, UTILITIES_LIST info);

// Удаление списка
// Принимает: *list - указатель на список
void freeL(UList *list);
#endif


#ifdef UTILITIES_STACK
// Струтура односвязанного нециклического списка
// Поля: info - информационное поле; не допускается использование в структуре динамечски выделенных блоков памяти; при использовании указателей внутри структуры убедитесь, что все байты инициализированны
//		next - указатель на следующий элемент списка
typedef struct Stack {
	UTILITIES_STACK info;
	struct Stack *next;
} UStack;

// Вставка в стэк
// Принимает: *list - указатель на стэк
//		info - поле элемента, которого необходимо вставить
// Возвращает: указатель на вершину стэка
//		NULL при ошибки
UStack *insertS(UStack *list, UTILITIES_STACK info);

// Удаление из стэка
// Принимает: *list - указатель на стэк
//		*info - область памяти, куда будет записан результат
// Возвращает: указатель на вершину стэка
//		NULL при отсутствии следующего элемента
UStack *popS(UStack *list, UTILITIES_STACK *info);
#endif


#define INT_MAX_ 2147483647
#ifdef UTILITIES_QUEUE_WITH_PRIORITIES
// Струтура очереди с преорететами (неубывающая)
// Поля: weight - вес элемента
//		info - информационное поле
typedef struct QueueWP {
	UTILITIES_QUEUE_WITH_PRIORITIES info;
	int *weight;
} UQueueWP;

typedef struct HeadQueueWP {
	UQueueWP *arr;
	unsigned int size;
	unsigned int capacity;
} UHeadQueueWP;

UHeadQueueWP *createQWP(unsigned int capacity);

void freeQWP(UHeadQueueWP *queue);

int isEmptyQWP(UHeadQueueWP *queue);


int insertQ(UHeadQueueWP *queue, UTILITIES_QUEUE_WITH_PRIORITIES info , int *weight);

UTILITIES_QUEUE_WITH_PRIORITIES minimumQ(UHeadQueueWP *queue);

UTILITIES_QUEUE_WITH_PRIORITIES extractMin(UHeadQueueWP *queue);

int increaseKey(UHeadQueueWP *queue, int i, int *newWeight);
#endif


// Чтение строки
// Принимает: *fl - файл для чтения
// Возвращает: указатель на считанную строку
//		NULL при ошибки или EOF
char *readLine(FILE *fl, const char *mode);

// Чтение int
// Принимает: *a - область для чтения
//		*fl - файл для чтения
// Возвращает: 1 при успешном чтении 
//		-1 при достижении EOF
int readInt(int *a, FILE *fl);

// Чтение int
// Принимает: *a - область для чтения
//		*fl - файл для чтения
// Возвращает: 1 при успешном чтении 
//		-1 при достижении EOF
int readUInt(unsigned int *a, FILE *fl);

// Открытие файла
// Принимает: *fl - файл для чтения имени файла для открытия
//		mode - параметр открытия файла
// Возвращает: указатель на открытый файл
//		NULL при ошибки или EOF
FILE *openFile(FILE *fl, const char *mode);


// Рандомная генерация строки
// Принимает: n - длина строки
// Возвращает: указатель на сгенерированную строку
char *strGen(int n);

#endif
