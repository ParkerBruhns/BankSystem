#include "users.h"
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

Account* login(Account* users, int users_len, int* user_index) {
   Account* user = malloc(sizeof(Account));
   int continu = 1;
   int attempts = 0;

   printf("Please login\n");
   while (continu == 1) {
      char* name;
      printf("\tUsername: ");
      scanf("%s", name);
      for (int i = 0; i < users_len; i++) {
         if (strcmp(users[i].name, name) == 0) {
            *user_index = i;
            user = &users[i];
            continu = 0;
            break;
         }
      }

      if (continu == 1) {
         printf("That username does not exist, please try again.\n");
      }

      if (attempts > 5) {
         printf("You ran out of attempts, please try again later!");
         sleep(60);
         return NULL;
      }
      attempts++;
   }

   printf("Acconut: %s -- Bal: %d -- Pin: %d\n", user->name, user->bal, user->pin);

   continu = 1;
   attempts = 0;
   while (continu == 1 && attempts < 5) {
      char pin[100];
      char* remainder;
      int password;

      printf("Pin: ");
      scanf("%s", pin);

      password = (int) strtol(pin, &remainder, 10);

      printf("Pin- %d\n", password);
      if (password == user->pin) {
         return user;
      }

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
      printf("What would you like to do?\n");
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
            // printf("This option is not implemented yet. Please select another choice\n");
            printf("Your current balance is: %d\n", user->bal);
            break;
         case 2:
            printf("How much would you like to withdraw? ");
            scanf("%d", &number);
            withdraw(&user->bal, number);
            break;
         case 3:
            printf("How much would you like to withdraw? ");
            scanf("%d", &number);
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
