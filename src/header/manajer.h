#include <stdio.h>
#include <string.h>
#include "denah.h"
#include "user.h"
#include "lihat.h"

void LIHAT_ANTRIAN(Denah *hospital, Akun *CurrentUser, boolean isLogin);
void LihatUser(dataAkun *da, Akun *CurrentUser, boolean isLogin);
void LihatPasien(dataAkun *da, Akun *CurrentUser, boolean isLogin);
void LihatDokter(dataAkun *da, Akun *CurrentUser, boolean isLogin);
