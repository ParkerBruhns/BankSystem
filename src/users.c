#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "include/strlib.h"
#include "include/users.h"

Account new_user(int id, char* name, int bal, int pin, int is_admin) {
   Account user;
   user.id = id;
   user.name = name;
   user.bal = bal;
   user.pin = pin;
   user.is_admin = is_admin;
   return user;
}

void print_user(Account person) {
   printf("Name: %s -- Bal: %d\n", person.name, person.bal);
}

void deposit(Account* person, int num) {
   int* balptr = &person->bal;
   *balptr =  *balptr + num;
}

void withdraw(Account* person, int num) {
   int* balptr = &person->bal;
   *balptr = *balptr - num;
}


Account* populate_users(Account* users, FILE* file, int* user_count) {
   const int max_size = 100;
   int count = 0;
   
   if (file == NULL) {
      fprintf(stderr, "File was null\n");
      exit(EXIT_FAILURE);
   }

   char string[max_size];
   while (fgets(string, max_size, file)) {
      int tokens_len;
      char** tokens = string_split(string, &tokens_len, ",");

      int id = atoi(tokens[0]);
      char* name = strdup(l_trim(tokens[1]));
      int bal = atoi(tokens[2]);
      int pin = atoi(tokens[3]);
      int admin = atoi(tokens[4]);

      for (int i = 0; i < tokens_len; i++) {
         free(tokens[i]);
      }
      free(tokens);
      
      users[count] = new_user(id, name, bal, pin, admin);

      count++;
   }

   *user_count = count;

   return users;
}

void print_users(Account* users, int usersLength) {
   for (int i = 0; i < usersLength; i++) {
      print_user(users[i]);
   }
}

void change_pin(Account *user) {
   int pin;
   int attempts = 0;
   char new_pin[10];

   printf("What is your current pin? ");
   scanf("%d", &pin);

   while (pin != user->pin && attempts < 5) {
      printf("That pin is incorrect...\n");
      printf("What is your current pin? ");
      scanf("%d", &pin);
      attempts++;
   }

   printf("What would you like your new pin to be? ");
   scanf("%s", new_pin);

   int pass = 1;
   while (string_length(new_pin) != 4 && pass == 1) {
      printf("Invalid pin, pin has to be 4 numbers\n");   
      printf("What would you like your new pin to be? ");
      scanf("%s", new_pin);
      pass = 1;
      for (int i = 0; i < string_length(new_pin); i++) {
         if (!isdigit(new_pin[i])) {
            pass = 0;
            break;
         }
      }
   }

   int fresh_pin = atoi(new_pin);
   printf("Your new pin is: %d\n", fresh_pin);
   user->pin = fresh_pin;
}

char* user_to_csv(Account* user) {
   char* string = malloc(100 * sizeof(char));

   char id[100];
   sprintf(id, "%d", user->id);
   strcpy(string, id);
   strcat(string, ",");

   char* name = user->name;
   strcat(string, name);
   strcat(string, ",");

   // char* bal = malloc(100 * sizeof(char));
   char bal[100];
   sprintf(bal, "%d", user->bal);
   strcat(string, bal);
   strcat(string, ",");

   // char* pin = malloc(4 * sizeof(char));
   char pin[4];
   sprintf(pin, "%d", user->pin);
   strcat(string, pin);
   strcat(string, ",");

   // admin
   char admin[2];
   sprintf(admin, "%d", user->is_admin);
   strcat(string, admin);

   printf("String: %s\n", string);
   return string;
}

void store_users(Account* users, int users_length, FILE* file) {
   char* output = malloc(1000 * sizeof(char));
   printf("Users_length: %d\n", users_length);
   for (int i = 0; i < users_length; i++) {
      char* string = user_to_csv(&users[i]);
      strcat(string, "\n");

      // printf("CSV - %d: %s", i, string);

      strcat(output, string);

      // fputs(string, file);
      fprintf(file, string, i);
   }

   // printf("Output:\n%s\n", output);
}
