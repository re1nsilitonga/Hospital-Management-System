#ifndef LIHAT_H
#define LIHAT_H
#include "user.h"
#include "listdin.h"
#include "boolean.h"

char toLower(char c);
void toLowerString(char *str);
dataAkun Filter(dataAkun da, char *filter);
dataAkun SortAscID(dataAkun da);
dataAkun SortDscID(dataAkun da);
dataAkun SortAscUN(dataAkun da);
dataAkun SortDscUN(dataAkun da);
void TampilkanDataUser(dataAkun daRes, char *urutan, char *klasifikasi);
void TampilkanDataPasien(dataAkun daRes, char *urutan, char *klasifikasi);
void TampilkanDataDokter(dataAkun daRes, char *urutan, char *klasifikasi);
void LihatUser(dataAkun *da, Akun *CurrentUser, boolean isLogin);
void LihatPasien(dataAkun *da, Akun *CurrentUser, boolean isLogin);
void LihatDokter(dataAkun *da, Akun *CurrentUser, boolean isLogin);

#endif