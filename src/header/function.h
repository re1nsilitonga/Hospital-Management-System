#ifndef FUNCTION_H
#define FUNCTION_H

#include "boolean.h"
#include "listdin.h"
#include "set.h"
#include "user.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void stripNewline(char *input);
void registerAccount(dataAkun *da, Akun akun);
int findAccount(dataAkun *da, const char username[]);

void loadData(dataAkun *da);
void saveData(dataAkun *da);

void login(dataAkun *da, Akun *akun, boolean *isLogin);
void logout(Akun *CurrentUser, boolean *isLogin);
void regist(dataAkun *da);

void forgotPassword(dataAkun *da);
void help(Akun *akun, boolean *isLogin);

#endif
