#ifndef QUEUE_H
#define QUEUE_H

#include "user.h"
#include "user.h"
#include "boolean.h"
#include "map.h"
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 10

typedef struct
{
    Akun **pasien; // array pointer ke Akun (pasien)
    int kapasitas; // kapasitas array
    int length;    // jumlah elemen saat ini
    int head;      // indeks head (elemen pertama)
} Queue;

// Inisialisasi queue
void createQueue(Queue *q);

// Menambahkan pasien ke antrian
void enqueue(Queue *q, Akun *p);

// Mengeluarkan pasien dari antrian
Akun *dequeue(Queue *q);

// Cek apakah antrian kosong
int isQueueEmpty(Queue *q);

// Bebaskan memori
void freeQueue(Queue *q);

#endif
