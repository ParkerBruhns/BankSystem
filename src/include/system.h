
#ifndef SYSTEM_H
#define SYSTEM_H

#include "users.h"

Account* login(Account* users, int users_num, int* user_index);
void sentinel_loop(Account* users, int* users_len, Account* user);
void clear_terminal();

#endif
