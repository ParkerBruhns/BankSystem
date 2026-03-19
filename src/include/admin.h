#ifndef ADMIN_H
#define ADMIN_H

#include "users.h"

void remove_user(Account* users);
void edit_user(Account* users);
Account create_user(int num_users);

#endif
