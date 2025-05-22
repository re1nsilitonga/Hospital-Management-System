#ifndef LISTDIN_H
#define LISTDIN_H
#include "user.h"

void createTable(dataAkun *da, int kapasitas);

void dealocateTable(dataAkun *da);

void insertLast(dataAkun *da, Akun akun);

#endif
