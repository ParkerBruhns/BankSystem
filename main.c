#include <stdio.h>
#include <stdlib.h>
#include "strlib.h"
#include "users.h"
#include "system.c"

int main (int argc, char * argv[]) {
   // Data file path
   const char* file_path = "data.txt";

   // Open data file
   FILE* file = fopen(file_path, "r");
   if (file == NULL) {
      fprintf(stderr, "File creation failed\n");
      exit(EXIT_FAILURE);
   }


   // Initialize and populate users
   Account* users = malloc(100 * sizeof(Account));
   // Account users[100];
   int users_len;
   populate_users(users, file, &users_len);

   int user_index;
   Account* user = login(users, users_len, &user_index);

   print_user(*user);

   sentinel_loop(user);


   fclose(file);

   free(users);

   exit(EXIT_SUCCESS);
   return 0;
}
