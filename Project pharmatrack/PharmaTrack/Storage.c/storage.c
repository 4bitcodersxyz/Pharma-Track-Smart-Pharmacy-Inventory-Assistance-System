#include "storage.h"
#include <stdio.h>
#include <stdlib.h>

#define INITIAL_CAPACITY 128
#define DATA_FILE "pharmatrack.dat"

/* dynamic storage */
Medicine *meds = NULL;
int capacity = 0;
int count = 0;

/* id usage tracking */
int *id_used = NULL;
int id_used_size = 0;
int next_id_high = 1;

/* Capacity control */
void ensureCapacity() {
    if (!meds) {
        capacity = INITIAL_CAPACITY;
        meds = (Medicine*)malloc(sizeof(Medicine) * capacity);
        if (!meds) {
            perror("malloc");
            exit(1);
        }
    } else if (count >= capacity) {
        capacity *= 2;
        Medicine *tmp = (Medicine*)realloc(meds, sizeof(Medicine) * capacity);
        if (!tmp) {
            perror("realloc");
            exit(1);
        }
        meds = tmp;
    }
}

/* ID tracking */
void ensureIdUsedSize(int id) {
    if (id <= 0) return;

    if (id_used_size == 0) {
        id_used_size = INITIAL_CAPACITY * 2;
        id_used = (int*)calloc(id_used_size + 1, sizeof(int));
        if (!id_used) {
            perror("calloc");
            exit(1);
        }
    }

    if (id > id_used_size) {
        int newsize = id_used_size;
        while (newsize < id) newsize *= 2;

        int *tmp = (int*)realloc(id_used, sizeof(int) * (newsize + 1));
        if (!tmp) {
            perror("realloc");
            exit(1);
        }

        for (int i = id_used_size + 1; i <= newsize; ++i)
            tmp[i] = 0;

        id_used = tmp;
        id_used_size = newsize;
    }
}

int getNextAvailableID() {
    ensureIdUsedSize(1);
    for (int i = 1; i <= id_used_size; ++i)
        if (id_used[i] == 0)
            return i;

    ensureIdUsedSize(id_used_size + 1);
    for (int i = 1; i <= id_used_size; ++i)
        if (id_used[i] == 0)
            return i;

    return ++next_id_high;
}

void markIdUsed(int id) {
    if (id <= 0) return;
    ensureIdUsedSize(id);
    id_used[id] = 1;
    if (id >= next_id_high)
        next_id_high = id + 1;
}

void markIdUnused(int id) {
    if (id <= 0) return;
    ensureIdUsedSize(id);
    id_used[id] = 0;
}

/* File I/O */
void saveToFile() {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (!fp) {
        perror("fopen");
        printf("Error saving inventory file.\n");
        return;
    }

    if (fwrite(&count, sizeof(int), 1, fp) != 1 ||
        fwrite(&next_id_high, sizeof(int), 1, fp) != 1) {
        perror("fwrite header");
        fclose(fp);
        return;
    }

    if (count > 0) {
        if (fwrite(meds, sizeof(Medicine), count, fp) != (size_t)count)
            perror("fwrite data");
    }

    fclose(fp);
}

void loadFromFile() {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) return;

    int file_count = 0;
    int file_next = 1;

    if (fread(&file_count, sizeof(int), 1, fp) != 1 ||
        fread(&file_next, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        return;
    }

    if (file_count <= 0) {
        next_id_high = file_next;
        fclose(fp);
        return;
    }

    capacity = INITIAL_CAPACITY;
    while (capacity < file_count)
        capacity *= 2;

    meds = (Medicine*)malloc(sizeof(Medicine) * capacity);
    if (!meds) {
        perror("malloc");
        fclose(fp);
        exit(1);
    }

    size_t read = fread(meds, sizeof(Medicine), file_count, fp);
    count = (int)read;
    next_id_high = file_next;

    for (int i = 0; i < count; ++i)
        markIdUsed(meds[i].id);

    fclose(fp);
}

/* Cleanup */
void freeAll() {
    if (meds) free(meds);
    if (id_used) free(id_used);
}
