#include "medicine.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #define clearScreen() system("cls")
#else
    #include <unistd.h>
    #define clearScreen() system("clear")
#endif

/* Save medicines */
void saveMedicinesToFile(Medicine *meds, int count) {
    FILE *fp = fopen(MED_FILE, "wb");
    if (!fp) {
        perror("fopen");
        return;
    }

    fwrite(&count, sizeof(int), 1, fp);
    if (count > 0)
        fwrite(meds, sizeof(Medicine), count, fp);

    fclose(fp);
}

/* Load medicines */
Medicine* loadMedicinesFromFile(int *count) {
    FILE *fp = fopen(MED_FILE, "rb");
    if (!fp) {
        *count = 0;
        return NULL;
    }

    int file_count = 0;
    fread(&file_count, sizeof(int), 1, fp);

    if (file_count <= 0) {
        fclose(fp);
        *count = 0;
        return NULL;
    }

    Medicine *meds = (Medicine*)malloc(sizeof(Medicine) * file_count);
    if (!meds) {
        perror("malloc");
        exit(1);
    }

    fread(meds, sizeof(Medicine), file_count, fp);
    fclose(fp);

    *count = file_count;
    return meds;
}

/* Find medicine */
int findMedicineIndexById(Medicine *meds, int count, int id) {
    for (int i = 0; i < count; i++) {
        if (meds[i].id == id)
            return i;
    }
    return -1;
}

/* Add medicine */
void addMedicine() {
    clearScreen();
    printf("=========== ADD MEDICINE ===========\n");

    int count = 0;
    Medicine *meds = loadMedicinesFromFile(&count);

    Medicine m;
    printf("Medicine ID: ");
    scanf("%d", &m.id);
    getchar();

    if (findMedicineIndexById(meds, count, m.id) != -1) {
        printf("Medicine with this ID already exists.\n");
        free(meds);
        getchar();
        return;
    }

    printf("Name: ");
    safeFgets(m.name, sizeof(m.name));
    printf("Company: ");
    safeFgets(m.company, sizeof(m.company));
    printf("Quantity: ");
    scanf("%d", &m.quantity);
    printf("Price: ");
    scanf("%f", &m.price);
    getchar();

    Medicine *new_meds = realloc(meds, sizeof(Medicine) * (count + 1));
    if (!new_meds) {
        perror("realloc");
        exit(1);
    }

    meds = new_meds;
    meds[count++] = m;

    saveMedicinesToFile(meds, count);
    free(meds);

    printf("Medicine added successfully.\n");
    getchar();
}

/* View medicines */
void viewMedicines() {
    clearScreen();
    printf("=========== MEDICINE LIST ===========\n");

    int count = 0;
    Medicine *meds = loadMedicinesFromFile(&count);
    if (count == 0) {
        printf("No medicines found.\n");
        getchar();
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("ID: %d | %s | %s | Qty: %d | Price: %.2f",
               meds[i].id,
               meds[i].name,
               meds[i].company,
               meds[i].quantity,
               meds[i].price);

        if (meds[i].quantity <= LOW_STOCK_THRESHOLD)
            printf("  [LOW STOCK]");

        printf("\n");
    }

    free(meds);
    getchar();
}

/* Search medicine */
void searchMedicine() {
    clearScreen();
    printf("=========== SEARCH MEDICINE ===========\n");

    int count = 0;
    Medicine *meds = loadMedicinesFromFile(&count);
    if (count == 0) {
        printf("No medicines available.\n");
        getchar();
        return;
    }

    int id;
    printf("Enter medicine ID: ");
    scanf("%d", &id);
    getchar();

    int idx = findMedicineIndexById(meds, count, id);
    if (idx == -1) {
        printf("Medicine not found.\n");
    } else {
        Medicine m = meds[idx];
        printf("ID: %d\nName: %s\nCompany: %s\nQuantity: %d\nPrice: %.2f\n",
               m.id, m.name, m.company, m.quantity, m.price);
    }

    free(meds);
    getchar();
}

/* Update stock */
void updateStock() {
    clearScreen();
    printf("=========== UPDATE STOCK ===========\n");

    int count = 0;
    Medicine *meds = loadMedicinesFromFile(&count);
    if (count == 0) {
        printf("No medicines found.\n");
        getchar();
        return;
    }

    int id, add_qty;
    printf("Medicine ID: ");
    scanf("%d", &id);
    getchar();

    int idx = findMedicineIndexById(meds, count, id);
    if (idx == -1) {
        printf("Medicine not found.\n");
        free(meds);
        getchar();
        return;
    }

    printf("Add quantity: ");
    scanf("%d", &add_qty);
    getchar();

    meds[idx].quantity += add_qty;
    saveMedicinesToFile(meds, count);

    free(meds);
    printf("Stock updated.\n");
    getchar();
}

/* Billing */
void billingMenu() {
    clearScreen();
    printf("=========== BILLING ===========\n");

    int count = 0;
    Medicine *meds = loadMedicinesFromFile(&count);
    if (count == 0) {
        printf("No medicines available.\n");
        getchar();
        return;
    }

    float total = 0.0f;

    while (1) {
        int id, qty;
        printf("Enter medicine ID (0 to finish): ");
        scanf("%d", &id);
        getchar();

        if (id == 0)
            break;

        int idx = findMedicineIndexById(meds, count, id);
        if (idx == -1) {
            printf("Invalid ID.\n");
            continue;
        }

        printf("Quantity: ");
        scanf("%d", &qty);
        getchar();

        if (qty > meds[idx].quantity) {
            printf("Not enough stock.\n");
            continue;
        }

        float cost = qty * meds[idx].price;
        meds[idx].quantity -= qty;
        total += cost;

        printf("Added %.2f to bill.\n", cost);
    }

    saveMedicinesToFile(meds, count);
    free(meds);

    printf("\nTOTAL BILL: %.2f\n", total);
    getchar();
}
