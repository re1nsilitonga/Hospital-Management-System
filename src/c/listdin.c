#include "listdin.h"
#include <stdio.h>
#include <stdlib.h>

void createTable(dataAkun *da, int kapasitas) {
    da->data = (Akun *)malloc(kapasitas * sizeof(Akun));
    da->jumlah = 0;
    da->kapasitas = kapasitas;
}

void dealocateTable(dataAkun *da) {
    free(da->data);
    da->jumlah = 0;
    da->kapasitas = 0;
}

void insertLast(dataAkun *da, Akun akun) {
    if (da->jumlah == da->kapasitas) {
        da->kapasitas *= 2;
        da->data = realloc(da->data, da->kapasitas * sizeof(Akun));
        if (da->data == NULL) {
            printf("Memory allocation failed!\n");
            exit(1);
        }
    }

    da->data[da->jumlah] = akun;
    da->jumlah++;
}
