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

    LIHAT_DENAH(hospital, isLogin);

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

            char dokterUsername[20];
            strncpy(dokterUsername, ruangan->dokter->Username, sizeof(dokterUsername) - 1);
            dokterUsername[sizeof(dokterUsername) - 1] = '\0';
            capitalizeCommand(dokterUsername);

            // Header ruangan
            printf("============ %s ============\n", ruangan->kode);
            printf("Kapasitas  : %d\n", hospital->kapasitasRuang);
            printf("Dokter     : Dr.%s\n", dokterUsername);

            // Pasien di dalam ruangan
            printf("Pasien di dalam ruangan:\n");
            if (ruangan->jumlahPasien > 0 && ruangan->pasien != NULL)
            {
                for (int k = 0; k < ruangan->jumlahPasien; ++k)
                {
                    char pasienUsername[20];
                    strncpy(pasienUsername, ruangan->pasien[k].Username, sizeof(pasienUsername) - 1);
                    pasienUsername[sizeof(pasienUsername) - 1] = '\0';
                    capitalizeCommand(pasienUsername);
                    printf("  %d. %s\n", k + 1, pasienUsername);
                }
            }
            else
            {
                printf("  Tidak ada pasien di dalam ruangan saat ini.\n");
            }

            // Antrian pasien
            printf("Pasien di antrian:\n");
            if (ruangan->antrian.length > 0 && ruangan->antrian.pasien != NULL)
            {
                for (int k = 0; k < ruangan->antrian.length; ++k)
                {
                    char pasienAntrianUsername[20];
                    strncpy(
                        pasienAntrianUsername,
                        ruangan->antrian.pasien[(ruangan->antrian.head + k) % ruangan->antrian.kapasitas]->Username,
                        sizeof(pasienAntrianUsername) - 1);
                    pasienAntrianUsername[sizeof(pasienAntrianUsername) - 1] = '\0';
                    capitalizeCommand(pasienAntrianUsername);
                    printf("  %d. %s\n", k + 1, pasienAntrianUsername);
                }
            }
            else
            {
                printf("  Tidak ada pasien di antrian saat ini.\n");
            }
        }
    }
}