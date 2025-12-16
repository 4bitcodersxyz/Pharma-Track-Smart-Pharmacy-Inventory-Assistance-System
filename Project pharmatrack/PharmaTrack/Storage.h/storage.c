#ifndef STORAGE_H
#define STORAGE_H

#include "medicine.h"

/* dynamic storage */
extern Medicine *meds;
extern int capacity;
extern int count;

/* ID usage tracking */
extern int *id_used;
extern int id_used_size;
extern int next_id_high;

/* Inventory persistence */
void saveToFile();
void loadFromFile();

/* Capacity management */
void ensureCapacity();

/* ID management */
void ensureIdUsedSize(int id);
int getNextAvailableID();
void markIdUsed(int id);
void markIdUnused(int id);

/* Cleanup */
void freeAll();

#endif
