#ifndef DEFENDER_LISTTABLE
#define DEFENDER_LISTTABLE


typedef struct KeySpace {
	char *key;
	unsigned int release;
	char *value;
	struct KeySpace *next;
	struct KeySpace *prev;
} ListKeySpace;

typedef struct Table {
	ListKeySpace *head;
	ListKeySpace *tail;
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

void clearlKeySpace(ListKeySpace *ptr);
int lastlTable(ListTable *table, char *key);

typedef struct Iterator {
	ListTable *table;
	ListKeySpace *data;
} ListTableIterator;


// Создание итератора
// Принимает: -
// Возвращает: указатель на итератор
ListTableIterator *createlTIterator(ListTable *table);

// Удаление итератора
// Принимает: *ptr - указатель на итератор
// Возвращает: -
void clearlTIterartor(ListTableIterator *ptr);

// Сместить итератор
// Принимает: *ptr - указатель на итератор
// 		relativePos - Относительное смещение
//			0 - относительно нынешнего положения итератора
//			-1 - относительно конца всей таблицы
//			1 - относительно первого элемента 
//		resultPos - Результирующее смещении
// Возвращает: 0 при успешном выполнении или код ошибки
// 		Ошибки: 1 - не верный аргумент relativePos
//				2 - итератор не находится в выделенной области
int seeklTIterator(ListTableIterator *ptr, int relativePos, int resultPos);

// Вставка элемента
// Принимает: *table - указатель на таблицу
//		*key - ключ
//		*value - значение
// Возвращает: итератор на вставленный элемент или NULL при ошибки
ListTableIterator *addlTIterator(ListTable *table, char *key, char *value);

// Удаление элемента
// Принимает: *iterator - указатель на итератор удаляемого элемента
// Возвращает: итератор на следующий элемент или NULL при ошибки
ListTableIterator *removelTIterator(ListTableIterator *iterator);

// Поиск элемента
// Принимает: *table - указатель на таблицу
//		*key - ключ
//		release - версия искомого элемента (0 - для первого встречного)
// Возвращает: итератор на найденный элемент или NULL при ошибки
ListTableIterator *findlTIterator(ListTable *table, char *key, unsigned int release);

// Вывод информации на которую указывает итератор
// Принимает: *table - указатель на таблицу
// Возвращает: -
void printlTIterator(ListTableIterator *iterator);

#endif
