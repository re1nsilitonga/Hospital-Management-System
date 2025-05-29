#ifndef USER_H
#define USER_H

#include "obat.h"

typedef struct
{
    char Username[50];
    char Password[50];
    int Id;
    char Role[10];
    char RiwayatPenyakit[100];

    float SuhuTubuh;
    int TekananDarahSistolik;
    int TekananDarahDiastolik;
    int DetakJantung;
    float SaturasiOksigen;
    int KadarGulaDarah;
    float BeratBadan;
    int TinggiBadan;
    int KadarKolesterol;
    int Trombosit;

    dataObat inventoryObat;
    int jumlahObat;
} Akun;

typedef struct
{
    Akun *data;
    int jumlah;
    int kapasitas;
} dataAkun;

void initAkun(Akun *a);
void capitalizeCommand(char *str);
int isAngka(char c);

#endif
