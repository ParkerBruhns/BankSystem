#include <stdio.h>
#include <stdlib.h>
#include "files.h"

int file_length(FILE *file, int max_line_length) {
   int count = 0;
   if (file != NULL) {
      char string[max_line_length];
      while (fgets(string, max_line_length, file)) {
         count++; 
      }

   } else {
      fprintf(stderr, "File passed into file_length is NULL");
      exit(EXIT_FAILURE);
   }
   return count;
}

// void print_file(FILE* file) {
//    if (file != NULL) {
//       char string[500];
//       while (fscanf(file, string)) {
//          printf("%s", string);
//       }
//       
//    } else {
//       fprintf(stderr, "File passed into file_length is NULL");
//       exit(EXIT_FAILURE);
//    }
// }

void print_file(FILE* file) {
   if (file != NULL) {
        char buffer[500];

        size_t bytesRead;

        // Read data into the buffer until the end of the file
        while ((bytesRead = fread(buffer, 1, sizeof(buffer) - 1, file)) > 0) {
            // Null-terminate the buffer
            buffer[bytesRead] = '\0';

            // Print the buffer
            printf("%s", buffer);
        }

    } else {
        fprintf(stderr, "File passed into print_file is NULL");
        exit(EXIT_FAILURE);
    }
}
