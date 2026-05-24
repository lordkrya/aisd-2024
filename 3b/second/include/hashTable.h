#ifndef DEFENDER_HASHTABLE
#define DEFENDER_HASHTABLE

#define STEP_RANGE 10		// Размер шага (step = STEP_RANGE % capacity)
#define START_CAPACITY 6	// Начальный размер таблицы

// Хэш-таблица на основе вектора, использующая перемешивание сложением
typedef enum {FREE, DEL, BUSY} StatusHKS;

typedef struct KeySpace {
	StatusHKS status;		// Занятость элемента
	unsigned int key;		// Ключ (без повторений)
	unsigned int info;		// Информация
} HashKeySpace;

typedef struct Table {
	HashKeySpace *ks;		// Пространство ключей (всего 1 пространство)
	unsigned int capacity;	// Выделенная память под таблицу
	unsigned int size;		// Размер таблицы
	unsigned int step;
} HashTable;


// Создание таблицы
// Принимает: capacity - размер выделямой памяти
// Возвращает: указатель на таблицу
//		или NULL при ошибки выделения памяти
HashTable *createHT(unsigned int capacity);

// Удаление таблицы
// Принимает: *table - указатель на таблицу
void clearHT(HashTable *table);

// Добавление в таблицу
// Принимает: *table - указатель на указатель таблицы
//		key - ключ
//		info - значение
// Возвращает: 0 при успешном выполнении
//		1 данный ключ уже есть в таблице
//		2 при нехватки выделенной памяти
int addHT(HashTable **table, unsigned int key, unsigned int info);

// Удаление из таблицы
// Принимает: *table - указатель на таблицу
//		key - ключ
// Возвращает: 0 при успешном выполнении
//		1 при отсутствии элемента в таблице
int removeHT(HashTable *table, unsigned int key);

// Поиск элемента по ключу
// Принимает: *table - указатель на таблицу
//		key - ключ
// Возвращает: указатель на элемент таблицы
//		NULL при отсутствии элемента в таблице
HashKeySpace* findHT(HashTable *table, unsigned int key);

// Вывод элемента в stdin
// Принимает: *ks - указатель на элемент таблицы
void printHKS(HashKeySpace *ks);

// Вывод таблицы в stdin
// Принимает: *table - указатель на таблицу
void printHT(HashTable *table);

// Вывод всей таблицы в stdin
// Принимает: *table - указатель на таблицу
void printHTAll(HashTable *table);

// Запись в бинарный файл
int writeHT(HashTable *table, FILE *fl);

// Чтение из бинарного файла
int readHT(HashTable **table, FILE *fl);

// Получить значение выделенной памяти
unsigned int getCapacity(HashTable *table);

#endif
