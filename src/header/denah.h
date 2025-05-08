#ifndef DENAH_H
#define DENAH_H

#include "user.h"
#include "boolean.h"
#include "map.h"
#include <stdlib.h>
#include <string.h>

typedef struct {
    char kode[10];
    int jumlahPasien;
    Akun *dokter;
    Akun **pasien;
} Ruangan;

typedef struct {
    int panjang, lebar, kapasitasRuang;
    Ruangan **grid;
} Denah;

void LIHAT_DENAH(Denah *hospital);
void LIHAT_RUANGAN(Denah *hospital, const char *kode);

#endif