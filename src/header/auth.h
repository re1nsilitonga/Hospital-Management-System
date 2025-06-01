/*
 * auth.h
 *
 * Deklarasi fungsi-fungsi otentikasi dan manajemen akun user pada sistem rumah sakit.
 *
 * Penulis: Tim IF1210 Tubes 2025
 * Copyright (c) 2025 IF1210 K01
 */

#ifndef AUTH_H
#define AUTH_H

#include "boolean.h"
#include "listdin.h"
#include "set.h"
#include "denah.h"
#include "user.h"
#include "map.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void flushInput();
void stripNewline(char *input);
void registerAccount(dataAkun *da, MapAkun *akunMap, Akun *akun);
int findAccount(dataAkun *da, const char username[]);

void login(dataAkun *da, Akun *akun, boolean *isLogin);
void logout(Akun *CurrentUser, boolean *isLogin);
void regist(dataAkun *da, MapAkun *akunMap, boolean isLogin);
void TambahDokter(dataAkun *da, MapAkun *akunMap, Akun *CurrentUser, boolean isLogin);
void AssignDokter(Denah *hospital, dataAkun *da, Akun *CurrentUser, boolean isLogin);

void forgotPassword(dataAkun *da, Akun *CurrentUser, boolean *isLogin);
void help(Akun *akun, boolean *isLogin);

#endif
