#ifndef STRLIB_H
#define STRLIB_H

int string_length(char str[]);
char** string_split(char* string, int* token_count, const char* delim);
char* l_trim(char *s);

#endif
