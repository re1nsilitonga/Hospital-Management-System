#include "auth.h"
#include "listdin.h"
#include "set.h"
#include "map.h"
#include "load.h"
#include "denah.h"
#include "queue.h"
#include "manajer.h"
#include <stdio.h>

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <nama_folder>\n", argv[0]);
        return 1;
    }

    const char *folder = argv[1];

    // Alokasi memori untuk tabel data akun, tabel penyakit, tabel obat, inisialisasi map, dan denah
    dataAkun tabelAkun;
    tabelAkun.jumlah = 0;
    tabelAkun.kapasitas = 1000;
    tabelAkun.data = malloc(tabelAkun.kapasitas * sizeof(Akun));

    dataPenyakit tabelPenyakit;
    tabelPenyakit.jumlah = 0;
    tabelPenyakit.kapasitas = 1000;
    tabelPenyakit.data = malloc(tabelPenyakit.kapasitas * sizeof(Penyakit));

    dataObat tabelObat;
    tabelObat.jumlah = 0;
    tabelObat.kapasitas = 1000;
    tabelObat.data = malloc(tabelObat.kapasitas * sizeof(Obat));

    dataObatPenyakit tabelObatPenyakit;
    tabelObatPenyakit.jumlah = 0;
    tabelObatPenyakit.kapasitas = 1000;
    tabelObatPenyakit.data = malloc(tabelObatPenyakit.kapasitas * sizeof(ObatPenyakit));

    MapAkun akunMap;
    createMapAkun(&akunMap);
    MapPenyakit penyakitMap;
    createMapPenyakit(&penyakitMap);
    MapObat obatMap;
    createMapObat(&obatMap);
    MapObatPenyakit obatPenyakitMap;
    createMapObatPenyakit(&obatPenyakitMap);
    Denah hospital;

    if (!tabelAkun.data)
    {
        perror("Gagal alokasi memori");
        return 1;
    }
    if (!tabelPenyakit.data)
    {
        perror("Gagal alokasi memori");
        free(tabelAkun.data);
        return 1;
    }
    if (!tabelObat.data)
    {
        perror("Gagal alokasi memori");
        free(tabelAkun.data);
        free(tabelPenyakit.data);
        return 1;
    }
    if (!tabelObatPenyakit.data)
    {
        perror("Gagal alokasi memori");
        free(tabelAkun.data);
        free(tabelPenyakit.data);
        free(tabelObat.data);
        return 1;
    }

    // Load data akun, penyakit, obat, obatpenyakit lalu masukkan ke map dan denah
    if (!loadData(&tabelAkun, folder, &akunMap, &hospital, &tabelPenyakit, &penyakitMap, &obatMap, &obatPenyakitMap))
    {
        fprintf(stderr, "Gagal memuat data dari folder %s\n", folder);
        free(tabelAkun.data);
        free(tabelPenyakit.data);
        free(tabelObat.data);
        free(tabelObatPenyakit.data);
        return 1;
    }

    boolean isLogin = false;
    Akun akun;

    // Menu utama
    for (;;)
    {
        char input[100];
        printf(">>> ");
        fgets(input, sizeof(input), stdin);
        stripNewline(input);

        if (strcmp(input, "LOGIN") == 0)
        {
            login(&tabelAkun, &akun, &isLogin);
        }
        else if (strcmp(input, "LOGOUT") == 0)
        {
            logout(&akun, &isLogin);
        }
        else if (strcmp(input, "REGISTER") == 0)
        {
            regist(&tabelAkun, isLogin);
        }
        else if (strcmp(input, "HELP") == 0)
        {
            help(&akun, &isLogin);
        }
        else if (strcmp(input, "LUPA_PASSWORD") == 0)
        {
            forgotPassword(&tabelAkun, &akun, &isLogin);
        }
        else if (strcmp(input, "LIHAT_DENAH") == 0)
        {
            LIHAT_DENAH(&hospital);
        }
        else if (strncmp(input, "LIHAT_RUANGAN", 13) == 0)
        {
            int i = 13;
            while (input[i] == ' ')
                i++; // skip spasi

            char kode[10];
            int j = 0;
            while (input[i] != '\0' && input[i] != '\n' && input[i] != ' ' && j < 9)
            {
                kode[j++] = input[i++];
            }
            kode[j] = '\0'; // null-terminate

            if (j > 0)
            {
                LIHAT_RUANGAN(&hospital, kode);
            }
            else
            {
                printf("Kode ruangan tidak ditemukan!\n");
            }
        }
        else if (strcmp(input, "TAMBAH_DOKTER") == 0)
        {
            TambahDokter(&tabelAkun, &akun, isLogin);
        }
        else if (strcmp(input, "ASSIGN_DOKTER") == 0)
        {
            AssignDokter(&hospital, &tabelAkun, &akun, isLogin);
        }
        else if (strcmp(input, "LIHAT_ANTRIAN") == 0)
        {
            LIHAT_ANTRIAN(&hospital, &akun, isLogin);
        }
        else
        {
            break;
        }
    }

    // Membersihkan memori
    free(tabelAkun.data);
    for (int i = 0; i < hospital.panjang; ++i)
    {
        free(hospital.grid[i]);
    }
    free(hospital.grid);

    return 0;
}
