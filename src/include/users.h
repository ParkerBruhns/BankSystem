#ifndef USERS_H
#define USERS_H

#include <stdio.h>

typedef struct Acconut {
  int id;
  char* name;
  int bal;
  int pin;
  int is_admin;
} Account;

Account new_user(int id, char* name, int bal, int pin, int is_admin);
void print_user(Account person);
Account* populate_users(Account* users, FILE* file, int* user_count);
void print_users(Account* users, int usersLength);
void change_pin(Account *user);
char* user_to_csv(Account* user);
void store_users(Account* users, int users_length, FILE* file);

#endif
