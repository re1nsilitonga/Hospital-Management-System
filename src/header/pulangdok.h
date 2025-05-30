#ifndef PULANGDOK_H
#define PULANGDOK_H

#include <stdio.h>
#include <string.h>
#include "boolean.h"
#include "user.h"
#include "obat.h"
#include "penyakit.h"
#include "stack.h"
#include "map.h"
#include "queue.h"
#include "linkedlist.h"
#include "denah.h"
#include "dataperut.h"
#include "diagnosis.h"

void GetUrutanObatByPenyakitFromMap(char *namaPenyakit, MapObatPenyakit *mapObatPenyakit, MapObat *mapObat, dataPenyakit *dataPenyakit, Obat *urutanObat, int *jumlahUrutan);
<<<<<<< HEAD
void PulangDok(Akun *CurrentUser, boolean isLogin, Denah *hospital, DataPerutPasien *DaPerutPasien, MapObatPenyakit *mapObatPenyakit, MapObat *mapObat, dataPenyakit *dataPenyakit, dataAkun *da, MapLinkedListQueue *mapDoctorQueue);
=======
void PulangDok(Akun *CurrentUser, boolean isLogin, Denah *hospital, DataPerutPasien *DaPerutPasien, MapObatPenyakit *mapObatPenyakit, MapObat *mapObat, dataPenyakit *dataPenyakit, dataAkun *da, MapLinkedListQueue *mapDoctorQueue); 
>>>>>>> 7d51f1480126b89878264afb7a43f6b9c75001b0

#endif