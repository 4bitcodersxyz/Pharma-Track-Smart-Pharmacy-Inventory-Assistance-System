#include<stdio.h>
#include<string.h> //string er jonno //

//struct design//
typedef struct //datatype--> make it easy
{
    int id;
    char name[50];
    char useCase[50];      // What the medicine is used for //
    int quantity;
    float price;
    char expiry[11];       // Format: YYYY-MM-DD
    int shelfNo;
    int rowNo;

}Medicine;

//database
Medicine db[100];//100-->100 ta medicine  store kora jabe //
                //db-->variable , array of struct--> medicine list//
int count=0;


//Function Declaration//
void addMedicine();  //void use kora hoise karon eikhane function shudhu
                      //kaj korbe kono return korbe na //
void searchMedicine();
void checkExpairy();
void findAlternative();
void updateMedicine();
void billing();


int main(){
    int choice;

    while (1) // continuous menu
    {
           printf("\n=== PharmaTrack Basic System ===\n");
        printf("1. Add Medicine\n");
        printf("2. Search Medicine\n");
        printf("3. Check Expiry\n");
        printf("4. Find Alternatives\n");
        printf("5. Update Medicine\n");
        printf("6. Billing\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice); //user input

        switch (choice)
        {
          case 1: addMedicine();
           break;
        case 2: searchMedicine();
         break;
        case 3: checkExpiry(); 
        break;
        case 4: findAlternatives(); 
        break;
        case 5: updateMedicine(); 
        break;
        case 6: billing(); 
        break;
        case 7: return 0;  // exit program
        default: printf("Invalid choice!\n");
        }
    }
    
}

//***Function Definition***//

// 1️ ADD MEDICINE //
void addMedicine() {
    Medicine m; //m--> temporary variable -->user input 

    printf("\nEnter ID: ");
    scanf("%d", &m.id);

    printf("Enter Name: ");
    scanf(" %[^\n]", m.name); // take the full input though there is any 
                              //any kind of speach
                              //m-->struct variable//
                              
                            

    printf("Enter Use Case: ");
    scanf(" %[^\n]", m.useCase);

    printf("Enter Quantity: ");
    scanf("%d", &m.quantity);

    printf("Enter Price: ");
    scanf("%f", &m.price);

    printf("Enter Expiry (YYYY-MM-DD): ");
    scanf("%s", m.expiry);

    printf("Enter Shelf Number: ");
    scanf("%d", &m.shelfNo);

    printf("Enter Row Number: ");
    scanf("%d", &m.rowNo);

    db[count++] = m;// Add the medicine to the database //
                    //count--> track the medicine number //
    printf("Medicine Added Successfully!\n");
}


// 2️ SEARCH MEDICINE BY NAME //
void searchMedicine() {
    char key[50];
    printf("\nEnter Medicine Name to Search: ");
    scanf(" %[^\n]", key);

    for (int i = 0; i < count; i++) {
        if (strcmp(db[i].name, key) == 0) { //stracmp--> case insensitive compare//
            printf("\n--- Medicine Found ---\n");
            printf("ID: %d\n", db[i].id);
            printf("Name: %s\n", db[i].name);
            printf("Use: %s\n", db[i].useCase);
            printf("Quantity: %d\n", db[i].quantity);
            printf("Price: %.2f\n", db[i].price);
            printf("Expiry: %s\n", db[i].expiry);
            printf("Location: Shelf %d, Row %d\n", db[i].shelfNo, db[i].rowNo);
            return;
        }
    }
    printf("Medicine Not Found!\n");//no need use else if --> there is just one condition //
}

// 3️ *** CHECK EXPIRY***//
void checkExpiry() {
    char today[11];
    printf("\nEnter Today's Date (YYYY-MM-DD): ");
    scanf("%s", today);

    printf("\n--- Expired / Near Expiry Medicines ---\n");

    for (int i = 0; i < count; i++) {
        if (strcmp(db[i].expiry, today) <= 0) {
            printf("%s (Expiry: %s)\n", db[i].name, db[i].expiry);
        }
    }
}


// 4️ FIND ALTERNATIVES //
void findAlternatives() {
    char use[50];
    printf("\nEnter Use Case (ex: fever, cold): ");
    scanf(" %[^\n]", use);

    printf("\n--- Alternative Medicines ---\n");
    for (int i = 0; i < count; i++) {
        if (strcmp(db[i].useCase, use) == 0) {
            printf("%s - Price: %.2f\n", db[i].name, db[i].price);
        }
    }
}



// 5️ UPDATE MEDICINE (Quantity + Price)
void updateMedicine() {
    int id, newQty;
    float newPrice;

    printf("\nEnter Medicine ID to Update: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (db[i].id == id) {
            printf("Enter New Quantity: ");
            scanf("%d", &newQty);
            printf("Enter New Price: ");
            scanf("%f", &newPrice);

            db[i].quantity = newQty;
            db[i].price = newPrice;
        }
    }
}


// 6️⃣ BILLING
void billing() {
    char medName[50];
    int qty;

    printf("\nEnter Medicine Name: ");
    scanf(" %[^\n]", medName);

    printf("Enter Quantity: ");
    scanf("%d", &qty);

    for (int i = 0; i < count; i++) {
        if (strcmp(db[i].name, medName) == 0) {

            if (db[i].quantity >= qty) {
                float total = qty * db[i].price;
                db[i].quantity -= qty;

                printf("\n--- BILL ---\n");
                printf("Medicine: %s\n", medName);
                printf("Quantity: %d\n", qty);
                printf("Total Price: %.2f\n", total);
                return;
            } else {
                printf("Not enough stock!\n");
                return;
            }
        }
    }
    printf("Medicine Not Found!\n");
}








