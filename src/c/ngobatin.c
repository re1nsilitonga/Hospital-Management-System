#include <stdio.h>
#include <string.h>
#include "ngobatin.h"
#include "user.h"
#include "map.h"
#include "obat.h"
#include "queue.h"

void ngobatin(Akun *CurrentUser, DoctorQueueMap *doctorQueues, MapObatPenyakit *mapObatPenyakit, MapObat *mapObat, dataPenyakit *dataPenyakit) {
    if (!stringEquals(CurrentUser->Role, "dokter")) {
        printf("Akses ditolak! Fitur ini hanya untuk dokter.\n");
        return;
    }

    int doctorId = CurrentUser->Id;
    LinkedListQueue *doctorQueue = mapGetLinkedListQueue(&(doctorQueues->doctorQueues), doctorId);

    if (doctorQueue == NULL || isLinkedListQueueEmpty(doctorQueue)) {
        printf("Antrian pasien Anda kosong.\n");
        return;
    }

    Akun *pasien = peekLinkedListQueue(doctorQueue);  // Ganti dari dequeue ke peek

    if (pasien == NULL) {
        printf("Gagal mengambil pasien dari antrian.\n");
        return;
    }

    if (!isDiagnosis(pasien)) {
        printf("Pasien %s belum memiliki diagnosis yang valid.\n", pasien->Username);
        return;
    }

    if (strlen(pasien->RiwayatPenyakit) == 0 || 
        stringEquals(pasien->RiwayatPenyakit, "Tidak ada diagnosis yang cocok")) {
        printf("Pasien %s belum memiliki diagnosis yang valid.\n", pasien->Username);
        return;
    }

    printf("Memberikan obat kepada pasien %s dengan diagnosis: %s\n", pasien->Username, pasien->RiwayatPenyakit);

    boolean found = false;

    for (int i = 0; i < mapObatPenyakit->capacity; i++) {
        if (mapObatPenyakit->data[i].occupied) {
            ObatPenyakit *relasi = mapObatPenyakit->data[i].value;
            int idPenyakitPasien = -1;
            for (int j = 0; j < dataPenyakit->jumlah; j++) {
                if (stringEquals(dataPenyakit->data[j].NamaPenyakit, pasien->RiwayatPenyakit)) {
                    idPenyakitPasien = dataPenyakit->data[j].Id;
                    break;
                }
            }
            if (relasi->penyakit.Id == idPenyakitPasien) {
                Obat *obat = mapGetObat(mapObat, relasi->obat.id);
                if (obat != NULL) {
                    insertLastObat(&pasien->inventoryObat, *obat);
                    printf("Obat %s diberikan.\n", obat->nama);
                    found = true;
                }
            }
        }
    }

    if (!found) {
        printf("Tidak ditemukan obat yang sesuai untuk penyakit %s.\n", pasien->RiwayatPenyakit);
    } else {
        printf("Pemberian obat selesai.\n");
    }

    dequeueLinkedListQueue(doctorQueue);
    printf("Pasien %s telah dikeluarkan dari antrian.\n", pasien->Username);

    
}
