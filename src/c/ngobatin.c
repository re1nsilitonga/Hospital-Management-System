#include <stdio.h>
#include <string.h>
#include "ngobatin.h"
#include "user.h"
#include "map.h"
#include "obat.h"
#include "queue.h"

void ngobatin(Akun *CurrentUser, DoctorQueueMap *doctorQueues, MapObatPenyakit *mapObatPenyakit, MapObat *mapObat, dataPenyakit *dataPenyakit, Denah *hospital)
{
    if (!stringEquals(CurrentUser->Role, "dokter"))
    {
        printf("Akses ditolak! Fitur ini hanya untuk dokter.\n");
        return;
    }

    Ruangan *ruang_dokter = NULL;
    for (int i = 0; i < hospital->panjang && ruang_dokter == NULL; i++)
    {
        for (int j = 0; j < hospital->lebar && ruang_dokter == NULL; j++)
        {
            Ruangan *ruang = &hospital->grid[i][j];
            if (ruang->dokter != NULL && ruang->dokter->Id == CurrentUser->Id)
            {
                ruang_dokter = ruang;
            }
        }
    }

    if (ruang_dokter == NULL || ruang_dokter->jumlahPasien == 0)
    {
        printf("Tidak ada pasien di ruangan Anda.\n");
        return;
    }

    Akun *pasien = &(ruang_dokter->pasien[0]);
    extern dataAkun tabelAkun;
    Akun *real_pasien = NULL;
    for (int i = 0; i < tabelAkun.jumlah; i++)
    {
        if (tabelAkun.data[i].Id == pasien->Id)
        {
            real_pasien = &tabelAkun.data[i];
            break;
        }
    }
    if (real_pasien == NULL)
    {
        printf("Data pasien tidak ditemukan di database utama.\n");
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
                    insertLastObat(&real_pasien->inventoryObat, *obat); // Tambahkan ke inventory pasien asli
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
}
