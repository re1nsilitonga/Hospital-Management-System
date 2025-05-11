#ifndef TAMBAHDOKTER_H
#define TAMBAHDOKTER_H

#include "auth.h"

void registerAccount(dataAkun *da, Akun akun);
char toLower(char c);
void toLowerString(char *str);
int containsNumber(const char *str);

void TambahDokter(dataAkun *da, Akun *CurrentUser, boolean isLogin);
void AssignDokter(Denah *hospital, dataAkun *da, Akun *CurrentUser, boolean isLogin);

#endif
