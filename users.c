#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "strlib.h"
#include "users.h"

Account new_user(char* name, int bal, int id, int pin) {
   Account user;
   user.name = name;
   user.bal = bal;
   user.id = id;
   user.pin = pin;
   return user;
}

void print_user(Account person) {
   printf("Name: %s -- Bal: %d\n", person.name, person.bal);
}

void deposit(Account* person, int num) {
   int* balptr = &person->bal;
   *balptr =  *balptr + num;
}

void withdraw(int* balptr, int num) {
   *balptr = *balptr - num;
}

void print_file(FILE* file) {
   if (file != NULL) {
      char string[500];
      while (fgets(string, 500, file)) {
         printf("%s", string);
      }
   } else {
      printf("File is null");
      exit(10);
   }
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
      char* name = strdup(tokens[1]);
      int bal = atoi(tokens[2]);
      int pin = atoi(tokens[3]);

      for (int i = 0; i < tokens_len; i++) {
         free(tokens[i]);
      }
      free(tokens);
      
      users[count] = new_user(name, id, bal, pin);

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
   char* new_pin;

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
   printf("Your new pin is: %d", fresh_pin);
   user->pin = fresh_pin;
}
