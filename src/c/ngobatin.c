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

    // Cari semua obat yang harus diberikan untuk penyakit ini
    int idPenyakitPasien = -1;
    for (int k = 0; k < dataPenyakit->jumlah; k++)
    {
        if (strcmp(dataPenyakit->data[k].NamaPenyakit, pasien->RiwayatPenyakit) == 0)
        {
            idPenyakitPasien = dataPenyakit->data[k].Id;
            break;
        }
    }

    // Cari semua obat yang harus diberikan untuk penyakit ini
    idPenyakitPasien = -1;
    for (int k = 0; k < dataPenyakit->jumlah; k++)
    {
        if (strcmp(dataPenyakit->data[k].NamaPenyakit, pasien->RiwayatPenyakit) == 0)
        {
            idPenyakitPasien = dataPenyakit->data[k].Id;
            break;
        }
    }

    // Cek apakah pasien sudah pernah diberikan obat untuk diagnosis ini
    boolean sudahDiberiObat = false;
    for (int i = 0; i < real_pasien->inventoryObat.jumlah; i++)
    {
        for (int j = 0; j < mapObatPenyakit->capacity; j++)
        {
            if (mapObatPenyakit->data[j].occupied)
            {
                ObatPenyakit *relasi = mapObatPenyakit->data[j].value;
                if (relasi->penyakit.Id == idPenyakitPasien &&
                    real_pasien->inventoryObat.data[i].id == relasi->obat.id)
                {
                    sudahDiberiObat = true;
                    break;
                }
            }
        }
        if (sudahDiberiObat)
            break;
    }

    if (sudahDiberiObat)
    {
        printf("Pasien %s sudah pernah diberikan obat.\n", capPasienUsername);
        return;
    }

    // KASUS: Pasien tidak memiliki penyakit dan belum di diagnosis
    if (strlen(pasien->RiwayatPenyakit) == 0 || strcmp(pasien->RiwayatPenyakit, "Tidak ada diagnosis yang cocok") == 0)
    {
        printf("Pasien belum di diagnosis!\n");
        return;
    }

    // KASUS: Pasien tidak memiliki penyakit (sudah di-diagnosis, tapi hasilnya "Tidak ada diagnosis (file penyakit.csv tidak ditemukan)")
    if (strcmp(pasien->RiwayatPenyakit, "Tidak ada diagnosis (file penyakit.csv tidak ditemukan)") == 0)
    {
        printf("Pasien tidak memiliki penyakit!\n");
        return;
    }

    // KASUS: Pasien memiliki penyakit
    printf("%s terdiagnosa penyakit %s\n", capPasienUsername, pasien->RiwayatPenyakit);

    // Kumpulkan semua obat yang harus diberikan (urutkan berdasarkan urutan_minum)
    typedef struct
    {
        Obat obat;
        int urutan_minum;
    } ObatUrut;
    ObatUrut daftarObat[32];
    int jumlahObat = 0;

    for (int i = 0; i < mapObatPenyakit->capacity; i++)
    {
        if (mapObatPenyakit->data[i].occupied)
        {
            ObatPenyakit *relasi = mapObatPenyakit->data[i].value;
            if (relasi->penyakit.Id == idPenyakitPasien)
            {
                Obat *obat = mapGetObat(mapObat, relasi->obat.id);
                if (obat != NULL)
                {
                    daftarObat[jumlahObat].obat = *obat;
                    daftarObat[jumlahObat].urutan_minum = relasi->urutan_minum;
                    jumlahObat++;
                }
            }
        }
    }

    // Urutkan berdasarkan urutan_minum
    for (int i = 0; i < jumlahObat - 1; i++)
    {
        for (int j = 0; j < jumlahObat - i - 1; j++)
        {
            if (daftarObat[j].urutan_minum > daftarObat[j + 1].urutan_minum)
            {
                ObatUrut temp = daftarObat[j];
                daftarObat[j] = daftarObat[j + 1];
                daftarObat[j + 1] = temp;
            }
        }
    }

    if (jumlahObat == 0)
    {
        printf("Tidak ditemukan obat yang sesuai untuk penyakit %s.\n", pasien->RiwayatPenyakit);
        return;
    }

    printf("Obat yang diberikan:\n");
    int obatDiberikan = 0;
    for (int i = 0; i < jumlahObat; i++)
    {
        // Cek apakah obat sudah ada di inventory pasien
        boolean sudahAda = false;
        for (int j = 0; j < real_pasien->inventoryObat.jumlah; j++)
        {
            if (real_pasien->inventoryObat.data[j].id == daftarObat[i].obat.id)
            {
                sudahAda = true;
                break;
            }
        }
        if (!sudahAda)
        {
            insertLastObat(&real_pasien->inventoryObat, daftarObat[i].obat);
            printf("%d. %s\n", obatDiberikan + 1, daftarObat[i].obat.nama);
            obatDiberikan++;
        }
    }
    if (obatDiberikan == 0)
    {
        printf("Semua obat sudah ada di inventory pasien.\n");
    }
}
