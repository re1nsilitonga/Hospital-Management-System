#ifndef PASIEN_H
#define PASIEN_H
#include "user.h"
#include "denah.h"

void antrianSaya(Denah *hospital, Akun *CurrentUser, boolean isLogin);
void skipAntrian(Denah *hospital, Akun *CurrentUser, boolean isLogin);
void cancelAntrian(Denah *hospital, Akun *CurrentUser, boolean isLogin);

#endif