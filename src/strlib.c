#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "include/strlib.h"

int string_length(char str[]) {
   int count = 0;
   while (str[count] != '\0') {
      count++;
   }
   return count;
}

char** string_split(char* string, int* token_count, const char* delim) {
   const int max_tokens = 100;
   char** array = (char**) malloc(max_tokens * sizeof(char*));

   if (array == NULL) {
      fprintf(stderr, "Memory allocation error\n");
      exit(EXIT_FAILURE);
   }

   char* input_copy = strdup(string);
   if (input_copy == NULL) {
      fprintf(stderr, "Memory allocation error\n");
      exit(EXIT_FAILURE);
   }

   char* token = strtok(input_copy, delim);
 
   int count = 0;
   while (token != NULL) {
      array[count] = strdup(token);
      if (array == NULL) {
         fprintf(stderr, "Memory allocation error\n");
         exit(EXIT_FAILURE);
      }

      token = strtok(NULL, delim);
      count++;

      if (count >= max_tokens) {
         fprintf(stderr, "Maximum number of tokens exceeded\n");
         exit(EXIT_FAILURE);
      }
   }

   free(input_copy);

   *token_count = count;

   return array;
}

char* l_trim(char *s) {
   while(isspace(*s)) s++;
   return s;
}
