#ifndef TAMBAHDOKTER_H
#define TAMBAHDOKTER_H

#include "auth.h"

char toLower(char c);
void toLowerString(char *str);
int containsNumber(const char *str);

void TambahDokter(dataAkun *da, Akun *CurrentUser, boolean isLogin);
void AssignDokter(dataAssign *dAssign, dataAkun *dAkun);

#endif
