#include <stdlib.h>

#include "include/users.h"

void remove_user(Account* users) {
   printf("Option not implemented yet\n");
}

void edit_user(Account* users) {
   printf("Option not implemented yet\n");
}

Account create_user(int num_users) {
   num_users++;
   char* name = malloc(100 * sizeof(char));
   int bal;
   int pin;
   int is_admin;

   printf("Creating new user.\n");
   printf("\tEnter name: ");
   scanf("%s", name);
   printf("\tEnter bal: ");
   scanf("%d", &bal);
   printf("\tEnter pin: ");
   scanf("%d", &pin);
   printf("\tAdmin permissions: ");
   scanf("%d", &is_admin);

   printf("\nUser created!\n");
   printf("Id: %d - Name: %s - Bal: %d - Pin: %d - Admin: %d\n", num_users, name, bal, pin, is_admin);
   
   return new_user(num_users, name, bal, pin, is_admin);
}
