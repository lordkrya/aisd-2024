#ifndef DEFENDER_GRAPH
#define DEFENDER_GRAPH

#ifndef CAPACITY_INITIALY
#define CAPACITY_INITIALY 16
#endif

// Структура вершины
typedef struct Node {
	char *name;
	struct List *list;
} GNode;

// Структура ребра
typedef struct Edge {
	GNode *fromNode;
	GNode *toNode;
	int score;
} GEdge;

// Структура графа
typedef struct Graph {
	GNode *nodes;
	unsigned int size;
	unsigned int capacity;
} Graph;


// Создание графа
Graph *createG();

// Удаление графа
void freeG(Graph *graph);


// Вставка вершины
GNode *insertNG(Graph *graph, char *name);

// Вставка ребра
GEdge *insertEG(Graph *graph, GNode *first, GNode *second, int score);

// Поиск вершины
GNode *findNG(Graph *graph, char *name);

// Поиск ребра
GEdge *findEG(Graph *graph, GNode *first, GNode *second);

// Удаление вершины
void removeNG(Graph *graph, GNode *node);

// Удаление ребра
void removeEG(Graph *graph, GEdge *edge);


// Вывод графа в виде списка смежностей
void printG(Graph *graph);

// Изменить имя вершины
void changeNG(GNode *node, char *name);

// Изменить значение ребра
void changeEG(GEdge *edge, int score);


// Рендер графа в tree.png
void renderG(Graph *graph);


// Возвращает подграф потенциально возможных компаний в виде массива
GNode **parsingG(Graph *graph, GNode *node);

// Обработка результата parsingG
void printParsingG(GNode **res);

// Алгоритм Дейкстры
GNode **dijkstra(Graph *graph, GNode *from, GNode *to);

// Обработка результата dijkstra
void printDijkstraG(Graph *graph, GNode **res, GNode *from, GNode *to);

// Поиск компонент связанности
GNode ***fullParsingG(Graph *graph);

// Обработка результата fullParsingG
void printFullParsingG(GNode ***res);

#endif
