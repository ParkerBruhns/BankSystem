#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#include "include/system.h"
#include "include/users.h"
#include "include/admin.h"

Account* login(Account* users, int users_num, int* user_index) {
   Account* user;
   int cont = 1;
   int attempts = 0;

   printf("Please login\n");

   while (cont == 1 && attempts < 5) {
      char name[100];
      printf("\tUsername: ");
      scanf("%s", name);
      
      // Searches for new user in List
      for (int i = 0; i < users_num; i++) {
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
      attempts++;

      // Catch this error later
      if (attempts >= 5) {
         printf("You ran out of attempts, please try again later!\n");
         fprintf(stderr, "Closing Program");
         exit(EXIT_FAILURE);
      }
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
      attempts++;
      if (attempts > 5) {
         printf("You ran out of attempts, please try again later!");
         return NULL;
      }
   }

   // exit Failure
   printf("You ran out of attempts, please try again later!\n");
   fprintf(stderr, "Closing Program");
   exit(EXIT_FAILURE);
}

void sentinel_loop(Account* users, int* users_len, Account* user) {
   int choice = 0;
   int admin_console = 0;
   while (choice != 6) {
      // sleep(2);
      if (!admin_console) {
         printf("\nWhat would you like to do?\n");
         printf("\t1: View my current balance\n");
         printf("\t2: Withdraw money from my account\n");
         printf("\t3: Deposit money into my account\n");
         printf("\t4: Change my pin number\n");
         printf("\t5: Delete my account\n");
         printf("\t6: Quit\n");
         scanf("%d", &choice);
      }

      if ((choice == user->pin || admin_console) && user->is_admin) {
         if (choice == user->pin) {
            printf("You entered admin console.\n");
         }
         admin_console = 1;
         printf("What would you like to do?\n");
         printf("\t1: Add user\n");
         printf("\t2: Remove user\n");
         printf("\t3: Edit user\n");
         printf("\t4: Exit admin mode\n");
         printf("\t5: Quit\n");
         scanf("%d", &choice);

         switch (choice) {
            case 1:
               users[*users_len] = create_user(*users_len);
               *users_len += 1;
               // *users_len = *users_len + 1;
               break;
            case 2:
               remove_user(users);
               break;
            case 3:
               edit_user(users);
               break;
            case 4:
               admin_console = 0;
               printf("Exiting admin console.\n");
               break;
            case 5:
               choice = 6;
               break;
            default:
               printf("This is not an option, please select another choice.\n");
               clear_terminal();
               sleep(2);
               break;
         }

      } else {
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
         } // Switch
      } // else
   } // while
} // func
  //

void clear_terminal() {
  printf("\e[1;1H\e[2J");
}
