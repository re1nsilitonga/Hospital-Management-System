#ifndef DENAH_H
#define DENAH_H

#include "user.h"
#include "boolean.h"
#include "map.h"
#include "queue.h"
#include "lihat.h"
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char kode[22];
    int jumlahPasien;
    Akun *dokter;
    Akun *pasien;
    Queue antrian;
} Ruangan;

typedef struct
{
    int panjang, lebar, kapasitasRuang, kapasitasAntrian;
    Ruangan **grid;
} Denah;

void LIHAT_DENAH(Denah *hospital, boolean isLogin);
void LIHAT_RUANGAN(Denah *hospital, const char *kode, boolean isLogin);
void UBAH_DENAH(Denah *hospital, int newRows, int newCols, boolean isLogin, Akun *CurrentUser);
void PINDAH_DOKTER(Denah *hospital, const char *kodeAsal, const char *kodeTujuan, boolean isLogin, Akun *CurrentUser);
void createGrid(int nRows, int nCols, Ruangan ***grid);
void updateGrid(Denah *hospital, int newRows, int newCols);
void LIHAT_ANTRIAN(Denah *hospital, Akun *CurrentUser, boolean isLogin);
void LihatUser(dataAkun *da, Akun *CurrentUser, boolean isLogin);
void LihatPasien(dataAkun *da, Akun *CurrentUser, boolean isLogin);
void LihatDokter(dataAkun *da, Akun *CurrentUser, boolean isLogin);

#endif