#include <stdio.h>
#include <stdlib.h>

// #include "include/strlib.h"
// #include "include/files.h"
#include "include/users.h"
#include "include/system.h"

int main (int argc, char * argv[]) {
   // Data file path
   const char* file_path = "assets/data.txt";

   // Open data file that contains user data
   FILE* file = fopen(file_path, "r");
   // printf(file_path);
   if (file == NULL) {
      fprintf(stderr, "File creation failed\n");
      exit(EXIT_FAILURE);
   }

   // Initialize and populate users
   Account* users = malloc(100 * sizeof(Account));

   int users_len;
   populate_users(users, file, &users_len);
   printf("Num users og: %d\n", users_len);

   // index in users of user
   int user_index;
   Account* current_user = login(users, users_len, &user_index);
   printf("Num Users after login: %d\n", users_len);

   print_user(*current_user);

   sentinel_loop(users, &users_len, current_user);

   FILE* file_write = fopen(file_path, "w");
   if (file == NULL) {
      fprintf(stderr, "File creation failed\n");
      exit(EXIT_FAILURE);
   }

   store_users(users, users_len, file_write);


   fclose(file);

   free(users);

   exit(EXIT_SUCCESS);
}
