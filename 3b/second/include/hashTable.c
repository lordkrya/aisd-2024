#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include "hashTable.h"


// Хеш фукнция
unsigned int hashFunc(unsigned int key, unsigned int capacity, unsigned int stepI) {
	return (key + stepI) % capacity;
}

// Простое ли число
int isPrime(unsigned int a) {
	if (a % 2 == 0) return 0;
	for (unsigned int i = 3; i < sqrt(a) + 1; i += 2) {
		if (a % i == 0) return 0;
	}
	return 1;
}

// Поиск простого числа большего или равного заданному
unsigned int findPrime(unsigned int a) {
	if (a % 2 == 0) a++;
	if (isPrime(a)) return a;
	return findPrime(a + 2);
}


HashTable *createHT(unsigned int capacity) {
	HashTable *table = (HashTable*) calloc(1, sizeof(HashTable));
	if (!table) return NULL;
	table->capacity = findPrime(capacity);
	
	table->ks = (HashKeySpace*) calloc(table->capacity, sizeof(HashKeySpace));
	if (!table->ks) return NULL;

	unsigned int step = STEP_RANGE % table->capacity;
	if (step == 0) {
		table->step = 1; 
	} else {
		table->step = step;
	}
	return table;
}

void clearHT(HashTable *table) {
	free(table->ks);
	free(table);
}

// Расширение таблицы более чем в 2 раза
HashTable *reCreateHT(HashTable *table, unsigned int capacity) {
	HashTable *newTable = createHT(capacity);
	if (!newTable) return NULL;
	
	HashKeySpace *ks = NULL;
	for (unsigned int i = 0; i < table->capacity; i++) {
		if ((ks = &table->ks[i])->status == BUSY) {
			addHT(&newTable, ks->key, ks->info);
		}
	}
	
	clearHT(table);
	return newTable;
}

int addHT(HashTable **table, unsigned int key, unsigned int info) {
	if (findHT((*table), key)) return 1;
	if ((*table)->capacity <= (*table)->size) {
		if (!(*table = reCreateHT(*table, (*table)->capacity * 2 + 1))) return 2;
	}
	
	HashKeySpace *ks = NULL;
	for (unsigned int i = 0; i < (*table)->capacity; i++) {
		if ((ks = &(*table)->ks[hashFunc(key, (*table)->capacity, i * (*table)->step)])->status != BUSY) {
			ks->status = BUSY;
			ks->key = key;
			ks->info = info;
			(*table)->size += 1;
			return 0;
		}
	}
	return 3;
}

HashKeySpace* findHT(HashTable *table, unsigned int key) {
	HashKeySpace *ks = NULL;
	for (unsigned int i = 0; i < table->capacity; i++) {
		if ((ks = &table->ks[hashFunc(key, table->capacity, i * table->step)])->key == key && ks->status == BUSY) {
			return ks;
		}
		if (ks->status == FREE) return NULL;
	}
	return NULL;
}

int removeHT(HashTable *table, unsigned int key) {
	HashKeySpace *ks = findHT(table, key);
	if (!ks) return 1;
	ks->status = DEL;
	table->size -= 1;
	return 0;
}

void printHKS(HashKeySpace *ks) {
	printf("%u - %u\n", ks->key, ks->info);
}

void printHT(HashTable *table) {
	HashKeySpace *ks = NULL;
	printf("Key / Info\n");
	for (unsigned int i = 0; i < table->capacity; i++) {
		if ((ks = &table->ks[i])->status == BUSY) printHKS(ks);
	}
}

void printHKSAll(HashKeySpace *ks) {
	printf("%d. %u - %u\n", ks->status, ks->key, ks->info);
}

void printHTAll(HashTable *table) {
	HashKeySpace *ks = NULL;
	printf("Capacity: %d, Size: %d, Step: %d\n", table->capacity, table->size, table->step);
	printf("Busy / Key / Info\n");
	for (unsigned int i = 0; i < table->capacity; i++) {
		printHKSAll(&table->ks[i]);
	}
}

int writeHT(HashTable *table, FILE *fl) {
	int res = fwrite(&table->capacity, sizeof(unsigned int), 1, fl);
	res += fwrite(&table->size, sizeof(unsigned int), 1, fl);
	if (res != 2) return 1;
	res = fwrite(table->ks, sizeof(HashKeySpace), table->capacity, fl);
	if (res != table->capacity) return 1;
	return 0;
}

int readHT(HashTable **table, FILE *fl) {
	unsigned int capacity = 0, size = 0;
	int res = fread(&capacity, sizeof(unsigned int), 1, fl);
	res += fread(&size, sizeof(unsigned int), 1, fl);
	
	if (res != 2) return 1;
	if (capacity > (*table)->capacity) {
		clearHT(*table);
		*table = createHT(capacity);
	}

	(*table)->capacity = capacity;
	(*table)->size = size;
	
	res = fread((*table)->ks, sizeof(HashKeySpace), (*table)->capacity, fl);
	if (res != (*table)->capacity) return 1;
	return 0;
}

unsigned int getCapacity(HashTable *table) {
	return table->capacity;
}
