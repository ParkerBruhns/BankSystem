#include <stdio.h>

#ifndef USERS_H
#define USERS_H

// typedef struct Account Account;

typedef struct Account {
   char* name;
   int bal;
   int id;
   int pin;
} Account;

Account new_user(char* name, int bal, int id, int pin);
void print_user(Account person);
void deposit(Account* person, int num);
void withdraw(int* balptr, int num);
void print_file(FILE* file);
Account* populate_users(Account* users, FILE* file, int* num_users);
void print_users(Account* users, int usersLength);
void change_pin(Account* user);

#endif
