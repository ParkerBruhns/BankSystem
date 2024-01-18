#include "users.h"
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

Account* login(Account* users, int users_num, int* user_index) {
   Account* user;
   int cont = 1;
   int attempts = 0;

   printf("Please login\n");
   while (cont == 1 && attempts < 5) {
      char name[100];
      printf("\tUsername: ");
      scanf("%s", name);
      // char name2[100];
      // strcpy(name2, name);
      // printf("Name entered: %s\n", name);
      
      // Searches for new user in List
      for (int i = 0; i < users_num; i++) {

         char user_name[100];
         strcpy(user_name, users[i].name);
         printf("Stored username: %s\n", user_name);

         if (strcmp(users[i].name, name) == 0) {
            *user_index = i;
            user = malloc(sizeof(Account));
            user = &users[i];
            cont = 0;
            break;
         }
      }

      // If username did not exist
      if (cont == 1) {
         printf("That username does not exist, please try again.\n");
      }

      // If user took more than 5 attempts
      if (attempts == 5) {
         printf("You ran out of attempts, please try again later!\n");
         sleep(60);
         return NULL;
      }
      attempts++;
   }

   printf("Acconut: %s -- Bal: %d -- Pin: %d\n", user->name, user->bal, user->pin);

   // If username exists
   cont = 1;
   attempts = 0;
   while (cont == 1 && attempts < 5) {
      char pin[100];
      char* remainder;
      int password;

      printf("Pin: ");
      scanf("%s", pin);

      password = (int) strtol(pin, &remainder, 10);

      if (password == user->pin) {
         return user;
      }

      // If user took more than 5 attempts
      if (attempts > 5) {
         printf("You ran out of attempts, please try again later!");
         sleep(60);
         return NULL;
      }
      attempts++;
   }
   


   // exit(EXIT_FAILURE);
   return user;
}

void sentinel_loop(Account* user) {
   int choice = 0;
   while (choice != 6) {
      // sleep(2);
      // system("clear");
      printf("\nWhat would you like to do?\n");
      printf("\t1: View my current balance\n");
      printf("\t2: Withdraw money from my account\n");
      printf("\t3: Deposit money into my account\n");
      printf("\t4: Change my pin number\n");
      printf("\t5: Delete my account\n");
      printf("\t6: Quit\n");

      scanf("%d", &choice);
      switch (choice) {
         int number;
         case 1:
            printf("Your current balance is: %d\n", user->bal);
            break;
         case 2:
            printf("How much would you like to withdraw? ");
            scanf("%d", &number);
            withdraw(user, number);
            break;
         case 3:
            printf("How much would you like to deposit? ");
            scanf("%d", &number);
            deposit(user, number);
            break;
         case 4:
            change_pin(user);
            break;
         case 5:
            printf("This option is not implemented yet. Please select another choice\n");
            break;
         case 6:
            printf("Thank you for banking with us! Have a great day.\n");
            break;
         default:
            printf("This is not an option, please select another choice.\n");
            break;
      }
   } 
}

Account create_user () {
   char input[30];
   printf("Would you like to create a new user?");
   scanf("%s", input);

   if (strcmp(input, "yes") == 1 || strcmp(input, "y") == 1) {

   }
   return new_user("Susanne", 1000000000, 2, 5678);
}
