#include <stdio.h>
#include <stdlib.h>

#include "auth.h"
#include "medicine.h"
#include "utils.h"

#ifdef _WIN32
    #define clearScreen() system("cls")
#else
    #define clearScreen() system("clear")
#endif

int main() {
    /* Login / Register screen */
    initialScreen();

    /* Main system loop */
    int choice = 0;
    while (1) {
        clearScreen();
        printf("============================================\n");
        printf("        PHARMATRACK MANAGEMENT SYSTEM\n");
        printf("============================================\n");
        printf(" Logged in as: %s\n", currentUser.username);
        printf("--------------------------------------------\n");
        printf(" 1. Add Medicine\n");
        printf(" 2. View Medicines\n");
        printf(" 3. Search Medicine\n");
        printf(" 4. Update Medicine\n");
        printf(" 5. Delete Medicine\n");
        printf(" 6. Billing / Sell Medicine\n");
        printf(" 7. Low Stock Alert\n");
        printf(" 8. Logout\n");
        printf(" 9. Exit\n");
        printf("--------------------------------------------\n");
        printf(" Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            continue;
        }

        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}

        switch (choice) {
            case 1:
                addMedicine();
                break;
            case 2:
                viewMedicines();
                break;
            case 3:
                searchMedicine();
                break;
            case 4:
                updateMedicine();
                break;
            case 5:
                deleteMedicine();
                break;
            case 6:
                billing();
                break;
            case 7:
                lowStockAlert();
                break;
            case 8:
                initialScreen();
                break;
            case 9:
                clearScreen();
                printf("Thank you for using PharmaTrack.\n");
                exit(0);
            default:
                break;
        }
    }

    return 0;
}
