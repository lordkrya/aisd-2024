#ifndef DEFENDER_UTILITIES
#define DEFENDER_UTILITIES

// Чтение строки
// Принимает: *fl - файл для чтения
// Возвращает: указатель на считанную строку или NULL при ошибки или EOF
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
unsigned int readUInt(unsigned int *a, FILE *fl);

// Открытие файла
// Принимает: *fl - файл для чтения имени файла для открытия
//		mode - параметр открытия файла
// Возвращает: указатель на открытый файл или NULL при ошибки или EOF
FILE *openFile(FILE *fl, const char *mode);

#endif
