#include "manajer.h"

void LIHAT_ANTRIAN(Denah *hospital, Akun *CurrentUser, boolean isLogin)
{
    // Jika pengguna belum login maka tidak bisa akses
    if (!(isLogin))
    {
        printf("Silahkan log in terlebih dahulu untuk mengakses menu ini.\n");
        return;
    }
    // Jika pengguna sudah log in maka perlu validasi role
    if (strcmp(CurrentUser->Role, "manager") != 0)
    { // Bukan manager
        printf("Menu ini hanya dapat diakses oleh manager!\n");
        return;
    }
    for (int i = 0; i < hospital->panjang; ++i)
    {
        for (int j = 0; j < hospital->lebar; ++j)
        {
            Ruangan *ruangan = &hospital->grid[i][j];
            if (ruangan->dokter == NULL)
                continue; // skip ruangan kosong

            // Cek apakah ruangan memiliki pasien atau antrian
            boolean adaPasien = ruangan->jumlahPasien > 0;
            boolean adaAntrian = ruangan->antrian.length > 0;

            // Header ruangan
            printf("============ %s ============\n", ruangan->kode);
            printf("Kapasitas  : %d\n", hospital->kapasitasRuang);
            printf("Dokter     : %s\n", ruangan->dokter->Username);

            // Pasien di dalam ruangan
            printf("Pasien di dalam ruangan:\n");
            if (ruangan->jumlahPasien > 0)
            {
                for (int k = 0; k < ruangan->jumlahPasien; ++k)
                {
                    printf("  %d. %s\n", k + 1, ruangan->pasien[k]->Username);
                }
            }
            else
            {
                printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
            }

            // Antrian pasien
            printf("Pasien di antrian:\n");
            if (ruangan->antrian.length > 0)
            {
                for (int k = 0; k < ruangan->antrian.length; ++k)
                {
                    printf("  %d. %s\n", k + 1, ruangan->antrian.pasien[(ruangan->antrian.head + k) % ruangan->antrian.kapasitas]->Username);
                }
            }
            else
            {
                printf("  Tidak ada pasien di antrian saat ini.\n");
            }
            printf("\n");
        }
    }
}