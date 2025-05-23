#ifndef MINUM_H
#define MINUM_H

#include "auth.h"
#include "stack.h"
#include "user.h"
#include "dataperut.h"

void InitPerut(dataAkun *da, DataPerutPasien *DPP);
void MinumObat(Akun *CurrentUser, boolean isLogin, DataPerutPasien *DaPerutPasien, dataAkun *da);
void Penawar(Akun *CurrentUser, boolean isLogin, DataPerutPasien *DaPerutPasien, dataAkun *da);

#endif