#ifndef LISTDIN_H
#define LISTDIN_H
#include "user.h"
#include "obat.h"
#include "penyakit.h"
#include "dataperut.h"

void createTableAkun(dataAkun *da, int kapasitas);
void dealocateTableAkun(dataAkun *da);
void insertLastAkun(dataAkun *da, Akun akun);
void sortID(dataAkun *da, boolean asc);
void sortNama(dataAkun *da, boolean asc);

void createTableObat(dataObat *do_, int kapasitas);
void dealocateTableObat(dataObat *do_);
void insertLastObat(dataObat *do_, Obat obat);
void DeleteObatAt(dataObat *do_, int idx);

void createTablePenyakit(dataPenyakit *dp, int kapasitas);
void dealocateTablePenyakit(dataPenyakit *dp);
void insertLastPenyakit(dataPenyakit *dp, Penyakit penyakit);

void createTableObatPenyakit(dataObatPenyakit *dop, int kapasitas);
void dealocateTableObatPenyakit(dataObatPenyakit *dop);
void insertLastObatPenyakit(dataObatPenyakit *dop, ObatPenyakit op);

void createListAkun(Akun **akun, int kapasitas);
void dealocateListAkun(Akun **akun);
void insertLastListAkun(Akun **akun, Akun akunBaru, int *jumlah, int *kapasitas);

void createTablePerutPasien(DataPerutPasien *DPP, int kapasitas);
void dealocateTablePerutPasien(DataPerutPasien *DPP);
void insertLastPerutPasien(DataPerutPasien *DPP, int idPasien, Obat obatPertama);

#endif
