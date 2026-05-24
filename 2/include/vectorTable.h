#ifndef DEFENDER_TABLE
#define DEFENDER_TABLE

#define DATA_TYPE_TABLE float
#define FORMAT_SPECIFIER_TABLE "%f "


// Вектор типа таблица
// VectorTable - элемент таблицы в котором хранятся ключ и значение
// HeadVectorTable - голова таблицы, n - выделенная память, end - занятая память, head - массив элементов
typedef struct VectorTable {
	DATA_TYPE_TABLE key;
	DATA_TYPE_TABLE data;
} VectorTable;

typedef struct HeadVectorTable {
	VectorTable *head;
	int n;
	int end;
} HeadVectorTable;

// Выделить память под таблицу
// Принимает: количество элементов таблицы
// Возвращает: указатель на таблицу
HeadVectorTable *newvTable(int n);

// Удалить таблицу
// Принимает: указатель на таблицу
void clearvTable(HeadVectorTable *table);

// Добавить элемент в таблицу
// Принимает: указатель на таблицу, ключ, значение
// Возвращает: код ошибки или 0 при успешном выполнении
// 	Ошибки: 1 - не удалось выделить память под новый элемент
int addvTable(HeadVectorTable *table, DATA_TYPE_TABLE key, DATA_TYPE_TABLE data);

// Отсортировать таблицу по ключу по возрастанию
// Принимает: указатель на таблицу
void sortKeyvTable(HeadVectorTable *table);

// Вывести таблицу в stdin
// Принимает: указатель на таблицу
void printvTable(HeadVectorTable *table);

#endif
