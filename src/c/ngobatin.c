#include <stdio.h>
#include <string.h>
#include "ngobatin.h"
#include "user.h"
#include "map.h"
#include "obat.h"
#include "queue.h"

void ngobatin(Akun *CurrentUser, DoctorQueueMap *doctorQueues, MapObatPenyakit *mapObatPenyakit, MapObat *mapObat, dataPenyakit *dataPenyakit)
{
    if (!stringEquals(CurrentUser->Role, "dokter"))
    {
        printf("Akses ditolak! Fitur ini hanya untuk dokter.\n");
        return;
    }

    int doctorId = CurrentUser->Id;
    LinkedListQueue *doctorQueue = mapGetLinkedListQueue(&(doctorQueues->doctorQueues), doctorId);

    if (doctorQueue == NULL || isLinkedListQueueEmpty(doctorQueue))
    {
        printf("Antrian pasien Anda kosong.\n");
        return;
    }

    Akun *pasien = peekLinkedListQueue(doctorQueue); // Ganti dari dequeue ke peek

    if (pasien == NULL)
    {
        printf("Gagal mengambil pasien dari antrian.\n");
        return;
    }

    char capPasienUsername[50];
    strcpy(capPasienUsername, pasien->Username);
    capitalizeCommand(capPasienUsername);

    if (!isDiagnosis(pasien))
    {
        printf("Pasien %s belum memiliki diagnosis yang valid.\n", capPasienUsername);
        return;
    }

    if (strlen(pasien->RiwayatPenyakit) == 0 ||
        stringEquals(pasien->RiwayatPenyakit, "Tidak ada diagnosis yang cocok"))
    {
        printf("Pasien %s belum memiliki diagnosis yang valid.\n", capPasienUsername);
        return;
    }

    char capDiagnosis[100];
    strcpy(capDiagnosis, pasien->RiwayatPenyakit);
    capitalizeCommand(capDiagnosis);

    printf("Memberikan obat kepada pasien %s dengan diagnosis: %s\n", capPasienUsername, capDiagnosis);

    boolean found = false;

    for (int i = 0; i < mapObatPenyakit->capacity; i++)
    {
        if (mapObatPenyakit->data[i].occupied)
        {
            ObatPenyakit *relasi = mapObatPenyakit->data[i].value;
            int idPenyakitPasien = -1;
            for (int j = 0; j < dataPenyakit->jumlah; j++)
            {
                char capNamaPenyakit[100];
                strcpy(capNamaPenyakit, dataPenyakit->data[j].NamaPenyakit);
                capitalizeCommand(capNamaPenyakit);
                if (stringEquals(capNamaPenyakit, capDiagnosis))
                {
                    idPenyakitPasien = dataPenyakit->data[j].Id;
                    break;
                }
            }
            if (relasi->penyakit.Id == idPenyakitPasien)
            {
                Obat *obat = mapGetObat(mapObat, relasi->obat.id);
                if (obat != NULL)
                {
                    insertLastObat(&pasien->inventoryObat, *obat);
                    char capObatNama[100];
                    strcpy(capObatNama, obat->nama);
                    capitalizeCommand(capObatNama);
                    printf("Obat %s diberikan.\n", capObatNama);
                    found = true;
                }
            }
        }
    }

    if (!found)
    {
        printf("Tidak ditemukan obat yang sesuai untuk penyakit %s.\n", capDiagnosis);
    }
    else
    {
        printf("Pemberian obat selesai.\n");
    }

    dequeueLinkedListQueue(doctorQueue);
    printf("Pasien %s telah dikeluarkan dari antrian.\n", capPasienUsername);
}
