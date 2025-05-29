#include "pasien.h"

void antrianSaya(Denah *hospital, Akun *CurrentUser, boolean isLogin)
{
    printf("\n");
    // Jika pengguna belum login, maka tidak bisa akses
    if (!(isLogin))
    {
        printf("Silahkan log in terlebih dahulu untuk mengakses menu ini.\n");
        return;
    }

    // Jika pengguna sudah login, maka perlu validasi role
    if (strcmp(CurrentUser->Role, "pasien") != 0)
    { // Bukan pasien
        printf("Menu ini hanya dapat diakses oleh pasien!\n");
        return;
    }

    // Cek apakah pasien sedang berada di dalam ruangan dokter
    for (int i = 0; i < hospital->panjang; i++)
    {
        for (int j = 0; j < hospital->lebar; j++)
        {
            Ruangan *ruang = &hospital->grid[i][j];
            for (int k = 0; k < ruang->jumlahPasien; k++)
            {
                if (ruang->pasien[k].Id == CurrentUser->Id)
                {
                    printf("Anda sedang berada di dalam ruangan dokter!\n");
                    return;
                }
            }
        }
    }

    // Cek apakah pasien ada di antrian
    for (int i = 0; i < hospital->panjang; i++)
    {
        for (int j = 0; j < hospital->lebar; j++)
        {
            for (int k = 0; k < hospital->grid[i][j].antrian.length; k++)
            {
                if (hospital->grid[i][j].antrian.pasien[k]->Id == CurrentUser->Id)
                {
                    printf("Status antrian Anda:\n");
                    char capDokterUsername[50];
                    strcpy(capDokterUsername, hospital->grid[i][j].dokter->Username);
                    capitalizeCommand(capDokterUsername);
                    printf("Dokter: %s\n", capDokterUsername);
                    printf("Ruangan: %s\n", hospital->grid[i][j].kode);
                    printf("Posisi antrian: %d dari %d\n", k + 1, hospital->grid[i][j].antrian.length);
                    return;
                }
            }
        }
    }

    printf("Anda belum terdaftar dalam antrian check-up!\n");
    printf("Silakan mendaftar untuk pemeriksaan dokter.\n");
    return;
}