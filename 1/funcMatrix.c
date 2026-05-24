#include <stdlib.h>
#include <stdio.h>

#include "matrix.h"

Matrix* newMatrix() {
	return (Matrix*) calloc(1, sizeof(Matrix));
}

void clearMatrix(Matrix *mtx) {
	free(mtx->arr);
	fclose(mtx->fl);
	free(mtx);
}

int openFile(Matrix *mtx, char *nameFile) {
	mtx->fl = fopen(nameFile, "r+");
	if (!mtx->fl) return 1;
	return 0;
}

int readHeadMatrix(Matrix *mtx) {
	int count = 0, pos = 0;
	fread(&(mtx->size), sizeof(int), 1, mtx->fl);
	mtx->arr = (Line*) calloc(mtx->size, sizeof(Line));
	if (!mtx->arr) return 1;

	pos = (1 + mtx->size) * sizeof(int);
	for (int i = 0; i < mtx->size; i++) {
		fread(&count, sizeof(int), 1, mtx->fl);
		mtx->arr[i].size = count;
		mtx->arr[i].position = count;
		pos += count;
	}
	return 0;
}

void printHeadMatrix(Matrix *mtx) {
	fwrite(&mtx->size, sizeof(int), 1, mtx->fl);
	for (int i = 0; i < mtx->size; i++) {
		fwrite(&mtx->arr[i].size, sizeof(int), 1, mtx->fl);
	}
}

int sumSymbl(int x) {
	int sm = 0;
	while (x) {
		sm += x % 10;
		x /= 10;
	}
	return sm;
}

int sumLine(Line ln, FILE *fl) {
	int sm = 0, Xij = 0;
	for (int i = 0; i < ln.size; i++) {
		fread(&Xij, sizeof(int), 1, fl);
		sm += sumSymbl(Xij);
	}
	return sm;
}

int resultVector(Matrix *mtx, Matrix *newMtx) {
	int sm = 0;
	int Xij = 0;

	newMtx->size = 1;
	newMtx->arr = (Line*) calloc(1, sizeof(Line));
	if (!newMtx->arr) return 1;
	newMtx->arr->size = mtx->size;

	printHeadMatrix(newMtx);

	for (int i = 0; i < mtx->size; i++) {
		sm = sumLine(mtx->arr[i], mtx->fl);
		fwrite(&sm, sizeof(int), 1, newMtx->fl);
	}
	return 0;
}

