#include "auth.h"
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

User currentUser;

/* Password hashing */
void hashPassword(const char *password, char *hash_output, int len) {
    if (!password || !hash_output || len <= 0) return;

    int i;
    for (i = 0; password[i] != '\0' && i < len - 1; ++i) {
        char c = password[i];
        if (c >= 'a' && c <= 'z')
            hash_output[i] = 'a' + (c - 'a' + HASH_KEY) % 26;
        else if (c >= 'A' && c <= 'Z')
            hash_output[i] = 'A' + (c - 'A' + HASH_KEY) % 26;
        else if (c >= '0' && c <= '9')
            hash_output[i] = '0' + (c - '0' + HASH_KEY) % 10;
        else
            hash_output[i] = c;
    }
    hash_output[i] = '\0';
}

/* User file handling */
void saveUsersToFile(User *users, int user_count) {
    FILE *fp = fopen(USER_FILE, "wb");
    if (!fp) {
        perror("fopen");
        printf("Error saving user file.\n");
        return;
    }

    if (fwrite(&user_count, sizeof(int), 1, fp) != 1) {
        perror("fwrite header");
        fclose(fp);
        return;
    }

    if (user_count > 0) {
        if (fwrite(users, sizeof(User), user_count, fp) != (size_t)user_count)
            perror("fwrite data");
    }

    fclose(fp);
}

User* loadUsersFromFile(int *user_count) {
    FILE *fp = fopen(USER_FILE, "rb");
    if (!fp) {
        *user_count = 0;
        return NULL;
    }

    int file_count = 0;
    if (fread(&file_count, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        *user_count = 0;
        return NULL;
    }

    if (file_count <= 0) {
        fclose(fp);
        *user_count = 0;
        return NULL;
    }

    User *users = (User*)malloc(sizeof(User) * file_count);
    if (!users) {
        perror("malloc");
        fclose(fp);
        exit(1);
    }

    size_t read = fread(users, sizeof(User), file_count, fp);
    *user_count = (int)read;
    fclose(fp);
    return users;
}

int findUserIndexByUsername(User *users, int user_count, const char *username) {
    if (!users) return -1;
    for (int i = 0; i < user_count; ++i) {
        if (strcmp(users[i].username, username) == 0)
            return i;
    }
    return -1;
}

/* Registration */
void registerUser() {
    clearScreen();
    printf("============================================\n");
    printf("  NEW USER REGISTRATION\n");
    printf("============================================\n");

    int user_count = 0;
    User *users = loadUsersFromFile(&user_count);

    char username[NAME_LEN];
    char password[NAME_LEN];
    char confirm_password[NAME_LEN];

    printf("Enter new username: ");
    safeFgets(username, sizeof(username));

    if (findUserIndexByUsername(users, user_count, username) != -1) {
        printf("\nError: Username already exists.\n");
        printf("Press ENTER to continue...");
        getchar();
        if (users) free(users);
        return;
    }

    while (1) {
        printf("Enter password (min 6 chars): ");
        getPassword(password, sizeof(password));
        if (strlen(password) < 6) {
            printf("Password too short.\n");
            continue;
        }

        printf("Confirm password: ");
        getPassword(confirm_password, sizeof(confirm_password));

        if (strcmp(password, confirm_password) == 0)
            break;

        printf("Passwords do not match.\n");
    }

    User new_user;
    strncpy(new_user.username, username, sizeof(new_user.username) - 1);
    hashPassword(password, new_user.password_hash, sizeof(new_user.password_hash));

    User *new_users = (User*)realloc(users, sizeof(User) * (user_count + 1));
    if (!new_users) {
        perror("realloc");
        exit(1);
    }

    users = new_users;
    users[user_count++] = new_user;

    saveUsersToFile(users, user_count);
    if (users) free(users);

    printf("\nRegistration successful!\n");
    printf("Press ENTER to continue...");
    getchar();
}

/* Login */
int login() {
    clearScreen();
    printf("============================================\n");
    printf("  PHARMATRACK LOGIN\n");
    printf("============================================\n");

    int user_count = 0;
    User *users = loadUsersFromFile(&user_count);

    if (user_count == 0) {
        printf("No users found. Please register.\n");
        if (users) free(users);
        registerUser();
        users = loadUsersFromFile(&user_count);
        if (user_count == 0) return 0;
    }

    char username[NAME_LEN];
    char password[NAME_LEN];
    char hashed_input[NAME_LEN];
    int attempts = 0;

    while (attempts < MAX_ATTEMPTS) {
        printf("Username: ");
        safeFgets(username, sizeof(username));
        printf("Password: ");
        getPassword(password, sizeof(password));

        int idx = findUserIndexByUsername(users, user_count, username);
        if (idx != -1) {
            hashPassword(password, hashed_input, sizeof(hashed_input));
            if (strcmp(hashed_input, users[idx].password_hash) == 0) {
                strncpy(currentUser.username, username, sizeof(currentUser.username) - 1);
#ifndef _WIN32
                usleep(1000000);
#endif
                if (users) free(users);
                return 1;
            }
        }

        attempts++;
        printf("Invalid credentials. Attempt %d of %d\n", attempts, MAX_ATTEMPTS);
    }

    if (users) free(users);
    return 0;
}

/* Password Reset */
void resetPassword() {
    clearScreen();
    printf("============================================\n");
    printf("  PASSWORD RESET\n");
    printf("============================================\n");

    int user_count = 0;
    User *users = loadUsersFromFile(&user_count);
    if (user_count == 0) {
        printf("No users registered.\n");
        printf("Press ENTER to continue...");
        getchar();
        return;
    }

    char username[NAME_LEN];
    char new_password[NAME_LEN];
    char confirm_password[NAME_LEN];

    printf("Enter your username: ");
    safeFgets(username, sizeof(username));

    int idx = findUserIndexByUsername(users, user_count, username);
    if (idx == -1) {
        printf("Username not found.\n");
        printf("Press ENTER to continue...");
        getchar();
        free(users);
        return;
    }

    while (1) {
        printf("Enter new password (min 6 chars): ");
        getPassword(new_password, sizeof(new_password));
        if (strlen(new_password) < 6) continue;

        printf("Confirm new password: ");
        getPassword(confirm_password, sizeof(confirm_password));

        if (strcmp(new_password, confirm_password) == 0)
            break;
    }

    hashPassword(new_password, users[idx].password_hash, sizeof(users[idx].password_hash));
    saveUsersToFile(users, user_count);

    free(users);
    printf("Password reset successful.\n");
    printf("Press ENTER to continue...");
    getchar();
}

/* Initial screen */
void initialScreen() {
    int choice = 0;
    while (choice != 4) {
        clearScreen();
        printf("============================================\n");
        printf("     PHARMATRACK SYSTEM ACCESS\n");
        printf("============================================\n");
        printf("  1. Login\n");
        printf("  2. Register\n");
        printf("  3. Reset Password\n");
        printf("  4. Exit\n");
        printf("Select an option: ");

        if (scanf("%d", &choice) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            continue;
        }

        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}

        switch (choice) {
            case 1:
                if (login()) return;
                break;
            case 2:
                registerUser();
                break;
            case 3:
                resetPassword();
                break;
            case 4:
                return;
            default:
                break;
        }
    }
}
