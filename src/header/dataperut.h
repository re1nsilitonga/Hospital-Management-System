#ifndef DATAPERUT_H
#define DATAPERUT_H

#include "stack.h"

typedef struct {
    int IdPasien;
    Stack Perut;
} PerutPasien;

typedef struct {
    PerutPasien *data;
    int jumlah;
    int kapasitas;
} DataPerutPasien;

#endif
