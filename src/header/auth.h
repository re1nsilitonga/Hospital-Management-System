#ifndef AUTH_H
#define AUTH_H

#include "boolean.h"
#include "listdin.h"
#include "set.h"
#include "denah.h"
#include "user.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void stripNewline(char *input);
char toLower(char c);
void toLowerString(char *str);
void registerAccount(dataAkun *da, Akun akun);
int findAccount(dataAkun *da, const char username[]);

void saveData(dataAkun *da);

void login(dataAkun *da, Akun *akun, boolean *isLogin);
void logout(Akun *CurrentUser, boolean *isLogin);
void regist(dataAkun *da, boolean isLogin);
void TambahDokter(dataAkun *da, Akun *CurrentUser, boolean isLogin);
void AssignDokter(Denah *hospital, dataAkun *da, Akun *CurrentUser, boolean isLogin);

void forgotPassword(dataAkun *da, Akun *CurrentUser, boolean *isLogin);
void help(Akun *akun, boolean *isLogin);

#endif
