#ifndef AUTH_H
#define AUTH_H

#include "medicine.h"

#define HASH_KEY 13
#define MAX_ATTEMPTS 3
#define USER_FILE "pharmatrack_users.dat"

typedef struct {
    char username[NAME_LEN];
    char password_hash[NAME_LEN];
} User;

/* Logged-in user */
extern User currentUser;

/* Auth functions */
void hashPassword(const char *password, char *hash_output, int len);
void saveUsersToFile(User *users, int user_count);
User* loadUsersFromFile(int *user_count);
int findUserIndexByUsername(User *users, int user_count, const char *username);

void registerUser();
int login();
void resetPassword();
void initialScreen();

#endif
