#include <stdio.h>
#include "user.h"
#include "denah.h"

extern dataAkun tabelAkun;

// Fungsi untuk menampilkan denah rumah sakit
void LIHAT_DENAH(Denah *hospital, boolean isLogin)
{
    // Jika pengguna belum login maka tidak bisa akses
    if (!(isLogin))
    {
        printf("Silahkan log in terlebih dahulu untuk mengakses menu ini.\n");
        return;
    }

    // Print header kolom angka
    printf("    ");
    for (int j = 0; j < hospital->lebar; j++)
    {
        printf("  %d   ", j + 1);
    }
    printf("\n");

    for (int i = 0; i < hospital->panjang; i++)
    {
        // Garis horizontal
        printf("  ");
        for (int j = 0; j < hospital->lebar; j++)
        {
            printf("+-----");
        }
        printf("+\n");

        // Baris dengan label huruf di kiri
        printf("%c ", 'A' + i);
        for (int j = 0; j < hospital->lebar; j++)
        {
            printf("| %-4s", hospital->grid[i][j].kode);
        }
        printf("|\n");
    }

    // Garis penutup terakhir
    printf("  ");
    for (int j = 0; j < hospital->lebar; j++)
    {
        printf("+-----");
    }
    printf("+\n");
}

Ruangan *cariRuangan(Denah *hospital, const char *kode)
{
    for (int i = 0; i < hospital->panjang; i++)
    {
        for (int j = 0; j < hospital->lebar; j++)
        {
            if (strcmp(hospital->grid[i][j].kode, kode) == 0)
            {
                return &hospital->grid[i][j];
            }
        }
    }
    return NULL; // Tidak ditemukan
}

// Fungsi untuk menampilkan informasi ruangan tertentu
void LIHAT_RUANGAN(Denah *hospital, const char *kode, boolean isLogin)
{
    // Jika pengguna belum login maka tidak bisa akses
    if (!(isLogin))
    {
        printf("Silahkan log in terlebih dahulu untuk mengakses menu ini.\n");
        return;
    }

    Ruangan *ruangan = cariRuangan(hospital, kode);
    if (!ruangan)
    {
        printf("Ruangan dengan kode %s tidak ditemukan!\n", kode);
        return;
    }

    printf("== Informasi Ruangan %s ==\n", ruangan->kode);

    if (ruangan->dokter != NULL)
    {
        char capUsername[50];
        strcpy(capUsername, ruangan->dokter->Username);
        capitalizeCommand(capUsername);
        printf("Dokter: %s\n", capUsername);
    }
    else
    {
        printf("Dokter: Tidak ada\n");
    }

    if (ruangan->jumlahPasien > 0)
    {
        printf("Pasien:\n");
        for (int i = 0; i < ruangan->jumlahPasien; i++)
        {
            char capUsername[50];
            strcpy(capUsername, ruangan->pasien[i].Username);
            capitalizeCommand(capUsername);
            printf("- %s\n", capUsername);
        }
    }
    else
    {
        printf("Pasien: Tidak ada\n");
    }
}

void createGrid(int nRows, int nCols, Ruangan ***grid)
{
    *grid = malloc(nRows * sizeof(Ruangan *));
    for (int i = 0; i < nRows; i++)
    {
        (*grid)[i] = malloc(nCols * sizeof(Ruangan));
    }
}