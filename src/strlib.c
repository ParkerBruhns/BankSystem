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

int is_integer(char* str) {
  char* endpoint;
  long val = strtol(str, &endpoint, 10);
  if (endpoint == str || *endpoint != '\0') {
    return 0;
  }
  return 1;
}

int str_contains(char* str, char c) {
  for (int i = 0; str[i] != '\0'; i++) {
    if (str[i] == c) {
      return 1;
    }
  }

  return 0;
}

void to_lower(char* str) {
  for (int i = 0; str[i] != '\0'; i++) {
    str[i] = tolower((unsigned char)str[i]);
  }
}
