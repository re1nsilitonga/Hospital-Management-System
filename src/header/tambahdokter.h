#ifndef TAMBAHDOKTER_H
#define TAMBAHDOKTER_H

#include "auth.h"

typedef struct{
    char dokter[100]
} ruang

typedef struct {
    ruang grid
    int rows;
    int cols;
} hospital;

char toLower(char c);
void toLowerString(char *str);
int containsNumber(const char *str);

void TambahDokter(dataAkun *da, Akun *CurrentUser, boolean isLogin);
void AssignDokter(Hospital *hospital, dataAkun *dAkun, Akun *CurrentUser, boolean isLogin);

#endif
