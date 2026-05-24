#ifndef DEFENDER_LISTTABLE
#define DEFENDER_LISTTABLE


typedef struct KeySpace {
	char *key;
	unsigned int release;
	char *value;
	struct KeySpace *next;
} ListKeySpace;

typedef struct Table {
	ListKeySpace *ks;
} ListTable;


// Выделение памяти под новую таблицу
// Принимает: -
// Возвращает: указатель на новую таблицу
ListTable *createlTable();

// Удаление таблицы
// Принимает: *table - указатель на таблицу
// Возвращает: -
void clearlTable(ListTable *table);

// Вставка нового элемента в таблицу с соблюдением ограничений на уникальность значений ключевой информации
// Принимает: *table - указатель на таблицу
// Возвращает: 0 при успешном выполнении или код ошибки
// 		Ошибки: 1 - не удалось выделить память под новый элемент
int addlTable(ListTable *table, char *key, char *value);

// Удаление из таблицы всех версий элемента, заданного ключом
// Принимает: *table - указатель на таблицу
// 		key - ключ удаляемых элементов
//		release - удаляемая версия элемента (0 - для удаления всех версий)
// Возвращает: -
void removelTable(ListTable *table, char *key, unsigned int release);

// Поиск в таблице всех версий элемента, заданного ключом
// Принимает: *table - указатель на таблицу
// 		key - ключ искомых элементов
//		release - версия искомого элемента (0 - для поиска всех версий)
// Возвращает: указатель на новую таблицу или NULL
// 		Ошибки: NULL - не удалось выделить память под новую таблицу
ListTable *findlTable(ListTable *table, char *key, unsigned int release);

// Вывод содержимого таблицы в стандартный поток
// Принимает: *table - указатель на таблицу
// Возвращает: -
void printlTable(ListTable *table);

// Импорт данных из текстового файла
// Принимает: *table - указатель на таблицу
// 		fl - указатель на файл
// Возвращает: 0 при успешном выполнении или код ошибки
// 		Ошибки: 1 - не удалось выделить память под новый элемент
int addFllTable(ListTable *table, FILE *fl);

#endif
