#ifndef CARI_USER_H
#define CARI_USER_H

#include "auth.h"
#include "boolean.h"
#include "listdin.h"
#include "set.h"
#include "denah.h"
#include "user.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void sortDataAkunByID(dataAkun *da);

void cariUser(dataAkun *da, Akun *CurrentUser, boolean isLogin);
void cariPasien(dataAkun *da, Akun *CurrentUser, boolean isLogin);
void cariDokter(dataAkun *da, Akun *CurrentUser, boolean isLogin);

int binarySearchID(dataAkun *da, int targetId);
int sequentialSearchName(dataAkun *da, const char *targetUsername);

#endif