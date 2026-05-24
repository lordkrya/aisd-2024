#include <stdlib.h>
#include <stdio.h>

#include "hashTable.h"


// Хэш фукнция
unsigned int hashFunc(unsigned int key, unsigned int capacity, unsigned int i) {
	return (key + i) % capacity;
}

// Алгоритм поиска НОД, если НОД(a, b) == 1, то числа взаимнопростые
unsigned int gcd(unsigned int a, unsigned int b) {
	unsigned int c;
	while(b) {
		c = a % b;
		a = b;
		b = c;
	}
	return a;
}

// Поиск взаимнопростых чисел в диапазоне [1, STEP_RANGE]
unsigned int stepRange(unsigned int capacity, unsigned int range) {
	for (unsigned int i = range; i != 1; i--) {
		if (gcd(capacity, i) == 1) return i;
	}
	return 1;
}


HashTable *createHT(unsigned int capacity) {
	HashTable *table = (HashTable*) calloc(1, sizeof(HashTable));
	if (!table) return NULL;
	table->ks = (HashKeySpace*) calloc(capacity, sizeof(HashKeySpace));
	if (!table->ks) return NULL;
	
	table->capacity = capacity;
	table->step = stepRange(capacity, STEP_RANGE);
	
	return table;
}

void clearHT(HashTable *table) {
	free(table->ks);
	free(table);
}

int addHT(HashTable *table, unsigned int key, unsigned int info) {
	if (table->capacity <= table->size) return 2;
	if (findHT(table, key)) return 1;
	HashKeySpace *ks = NULL;
	for (unsigned int i = 0; i < table->capacity; i++) {
		if ((ks = &table->ks[hashFunc(key, table->capacity, i * table->step)])->status != BUSY) {
			ks->status = BUSY;
			ks->key = key;
			ks->info = info;
			table->size += 1;
			return 0;
		}
	}
	return 2;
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
	printf("Busy/ Key / Info\n");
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
