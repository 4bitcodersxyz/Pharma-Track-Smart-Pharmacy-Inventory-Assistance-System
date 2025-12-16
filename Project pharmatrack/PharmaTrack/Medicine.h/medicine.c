#ifndef MEDICINE_H
#define MEDICINE_H

#define NAME_LEN 50
#define MED_FILE "pharmatrack_medicines.dat"
#define LOW_STOCK_THRESHOLD 5

typedef struct {
    int id;
    char name[NAME_LEN];
    char company[NAME_LEN];
    int quantity;
    float price;
} Medicine;

/* Medicine functions */
void addMedicine();
void viewMedicines();
void searchMedicine();
void updateStock();
void billingMenu();

/* File helpers */
void saveMedicinesToFile(Medicine *meds, int count);
Medicine* loadMedicinesFromFile(int *count);
int findMedicineIndexById(Medicine *meds, int count, int id);

#endif
