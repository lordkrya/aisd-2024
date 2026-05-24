#ifndef DEFENDER_LIST
#define DEFENDER_LIST

// Тип данных в списке
#define INFO_LIST unsigned int

// Список односторонний закольцованный
typedef struct List {
	INFO_LIST info;
	struct List *next;
} List;


// Очистка списка
void LFree(List **list);


// Добавление в конец списка
void LAdd(List **list, INFO_LIST info);

// Удаление элемента по номеру в списке
int LDel(List **list, unsigned int N);

// Поиск элемента по номеру в списке
int LFind(List **list, unsigned int N, INFO_LIST *res);

// Преобразование списка в вектор
INFO_LIST *LToVector(List **list, int *size);

#endif