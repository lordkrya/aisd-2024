#ifndef DEFENDER_BINTREE
#define DEFENDER_BINTREE

#define DATATYPE_INFO unsigned int
#define SPECIFIER_INFO "%u"

// Структура узла бинарного дерева
typedef struct Node {
	unsigned int key;									// Ключ
	DATATYPE_INFO info;									// Указатель на информацию
	unsigned int release;								// Версия элемента
	struct Node *left, *parent, *right, *next, *prev;	// Указатели на узлы: правое, левое, родительский, следующий, предыдущий
} bTNode;

// Структура дерева
typedef struct Tree {
	bTNode *head;
} bTree;


// Создание бинарного дерева
// Возвращает: указтель на бинарное дерево
//		NULL при нехватке памяти
bTree *createBT();

// Удаление бинарного дерева
// Принимает: указтель на бинарное дерево
void *freeBT(bTree *tree);


// Получить минимальный элемент поддерева
// Принимает: *node - указатель на узел
// Возвращает: указатель на найденный узел
//		NULL - если поддерево пустое
bTNode *minBTN(bTNode *node);

// Аналогичен minBTN, но возвращает максимальный элемент
bTNode *maxBTN(bTNode *node);

// Добавление в дерево
// Принимает: *tree - указатель на дерево
//		key - ключ
//		*info - указатель на тип данных DATATYPE_INFO (info != NULL)
// Возвращает: 0 при успешном выполнении
//		1 при отсутствии дерева или информации
//		2 при нехватке памяти
int addBT(bTree *tree, unsigned int key, DATATYPE_INFO info);

// Добавление в дерево
// Принимает: *tree - указатель на дерево
//		key - ключ
//		*info - указатель на тип данных DATATYPE_INFO (info != NULL)
// Возвращает: 0 при успешном выполнении
//		1 при отсутствии дерева
//		2 при нехватке памяти
int counterBT(bTree *tree, unsigned int key);

// Удаление из дерева
// Принимает: *tree - указатель на дерево
//		key - ключ
// Возвращает: 0 при успешном выполнении
//		1 при отсутствии дерева
//		2 при остутствии элемента
int delBT(bTree *tree, unsigned int key);

// Вывод содержимого узла
// Принимает: *node - узел дерева
void printBTN(bTNode *node);

// Вывод содержимого дерева в диапазоне
// Принимает: *tree - указатель на дерево
//		start - начало промежутка
//		end - конец промежутка (end >= start)
void printBT(bTree *tree, unsigned int start, unsigned int end);

// Вывод содержимого дерева в виде дерева
// Принимает: *tree - указатель на дерево
void printFullBT(bTree *tree);

// Поиск узла по ключу
// Принимает: *tree - указатель на дерево
//		key - ключ
//		version - порядковый номер узла (0 - для последней версии)
// Возвращает: указатель на найденный узел
//		NULL - если такого узла или версии нет
bTNode *findBT(bTree *tree, unsigned int key, unsigned int version);

// Поиск узла с наименьшим значением ключа, превышающим заданное
// Принимает: *tree - указатель на дерево
//		key - ключ
//		version - порядковый номер узла (начиная с 0)
// Возвращает: указатель на найденный узел
//		NULL - усли такого узла нет
bTNode *specFindBT(bTree *tree, unsigned int key, unsigned int version);

// Просмотр всего дерева
// Принимает: *tree - указатель на дерево
void parsingBT(bTree *tree);


// Рендер дерева в tree.png
// Принимает: *tree - указатель на дерево
//		mode - 1 с прошивкой, 2 с прошивкой в обе стороны, 0 без
void renderBT(bTree *tree, int mode);


// Проводит таймирование функции
// Принимает: start - минимальное кол-во элементов
//		end - максимальное кол-во элементов
//		step - шаг (изменение кол-во элементов при иследовании)
//		count - количество тестов для одного количества элементов
//		mode = 0 - функция addBT
//		mode = 1 - функция delBT
//		mode = 2 - функция parsingBRT
//		mode = 3 - функция findBT (и для любого другого mode)
//		*fl - указатель на файл, куда будет помещён результат
// Возвращает: 0 при успешном выполнении
// 		1 при нехватке памяти под дерево
//		2 при нехватке памяти под элемент
int genTimeBT(unsigned int start, unsigned int end, unsigned int step, unsigned int count, int mode, FILE *fl);

#endif
