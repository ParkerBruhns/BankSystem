#include <stdlib.h>
#include <ctype.h>
#include <stdio.h>

#include "include/users.h"
#include "include/strlib.h"

void remove_user(Account* users) {
   printf("Option not implemented yet\n");
}

void edit_user(Account* users) {
   printf("Option not implemented yet\n");
}

Account create_user(int num_users) {
   num_users++;
   char* name = malloc(100 * sizeof(char));
   int bal; // Account starting balance
   int pin; // Pin Number
   char* grant_admin = malloc(100 * sizeof(char)); // String for admin permissions
   int is_admin; // Value for admin permissions

   printf("Creating new user.\n");
   printf("\tEnter name: ");
   scanf("%s", name);
   printf("\tEnter bal: ");
   scanf("%d", &bal);
   printf("\tEnter pin: ");
   scanf("%d", &pin);
   printf("\tAdmin permissions: ");
   scanf("%s", grant_admin);

   printf("Entering grant_admin if statement\n");

   if (is_integer(grant_admin)) {
     printf("Is digit\n");
     int grant = atoi(grant_admin);
     if (grant > 0) {
       is_admin = 1;
     } else {
       is_admin = 0;
     }
     printf("Testing grant_admin\n");
   } else {
     printf("grant_admin before func: %s\n", grant_admin);
     to_lower(grant_admin);
     printf("grant_admin after func: %s\n", grant_admin);
     if (str_contains(grant_admin, 'y')) {
       is_admin = 1;
     } else {
       is_admin = 0;
     }
   }

   printf("\nUser created!\n");
   printf("Id: %d - Name: %s - Bal: %d - Pin: %d - Admin: %d\n", num_users, name, bal, pin, is_admin);
   
   return new_user(num_users, name, bal, pin, is_admin);
}
