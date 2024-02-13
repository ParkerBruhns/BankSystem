#include <stdio.h>

#ifndef USERS_H
#define USERS_H

// typedef struct Account Account;

typedef struct Account {
   char* name;
   int bal;
   int id;
   int pin;
   int is_admin;
} Account;

// Account create_user();
Account new_user(int id, char* name, int bal, int pin, int is_admin);
void print_user(Account person);
void deposit(Account* person, int num);
void withdraw(Account* person, int num);
Account* populate_users(Account* users, FILE* file, int* num_users);
void print_users(Account* users, int usersLength);
void change_pin(Account* user);
char* user_to_csv(Account* user);
void store_users(Account* users, int users_length, FILE* file);

#endif
