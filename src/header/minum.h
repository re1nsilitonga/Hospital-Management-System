#ifndef MINUM_H
#define MINUM_H

#include "auth.h"
#include "stack.h"
#include "user.h"
#include "dataperut.h"

void MinumObat(Akun *CurrentUser, boolean isLogin, DataPerutPasien *DaPerutPasien, dataAkun *da);
void Penawar(Akun *CurrentUser, boolean isLogin, DataPerutPasien *DaPerutPasien, dataAkun *da);

#endif