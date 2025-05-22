#ifndef MINUM_H
#define MINUM_H

#include "auth.h"
#include "stack.h"
#include "user.h"
#include "dataperut.h"

void MinumObat(Akun *CurrentUser, boolean isLogin, DataPerutPasien *DaPerutPasien);
void Penawar(Akun *CurrentUser, boolean isLogin, DataPerutPasien *DaPerutPasien);

#endif