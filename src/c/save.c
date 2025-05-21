// save.c
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "user.h" // definisi dataAkun, Akun

void Save(const char *folderName, dataAkun akunData)
{
    struct stat st = {0};
    char folderPath[256];

    // Karena program dijalankan dari dalam src/, folder simpanan langsung folderName
    snprintf(folderPath, sizeof(folderPath), "%s", folderName);

    // Cek apakah folder sudah ada
    if (stat(folderPath, &st) == -1)
    {
        printf("# Folder %s belum ada\n", folderName);
        printf("Saving…\n");
        printf("Membuat folder %s...\n", folderPath);

#ifdef _WIN32
        if (mkdir(folderPath) == -1)
        {
            perror("Gagal membuat folder");
            return;
        }
#else
        if (mkdir(folderPath, 0700) == -1)
        {
            perror("Gagal membuat folder");
            return;
        }
#endif
    }

    // Path file CSV user.csv
    char filePath[256];
    snprintf(filePath, sizeof(filePath), "%s/user.csv", folderPath);

    FILE *f = fopen(filePath, "w");
    if (!f)
    {
        perror("Gagal membuka file user.csv untuk ditulis");
        return;
    }

    // Tulis header
    fprintf(f, "id;username;password;role;riwayat_penyakit;suhu_tubuh;tekanan_darah_sistolik;"
               "tekanan_darah_diastolik;detak_jantung;saturasi_oksigen;kadar_gula_darah;"
               "berat_badan;tinggi_badan;kadar_kolesterol;kadar_kolesterol_ldl;trombosit\n");

    // Tulis data
    for (int i = 0; i < akunData.jumlah; i++)
    {
        Akun a = akunData.data[i];
        fprintf(f, "%d;%s;%s;%s;%s;", a.Id, a.Username, a.Password, a.Role, a.RiwayatPenyakit);

        if (a.SuhuTubuh >= 0)
            fprintf(f, "%.1f;", a.SuhuTubuh);
        else
            fprintf(f, ";");
        if (a.TekananDarahSistolik >= 0)
            fprintf(f, "%d;", a.TekananDarahSistolik);
        else
            fprintf(f, ";");
        if (a.TekananDarahDiastolik >= 0)
            fprintf(f, "%d;", a.TekananDarahDiastolik);
        else
            fprintf(f, ";");
        if (a.DetakJantung >= 0)
            fprintf(f, "%d;", a.DetakJantung);
        else
            fprintf(f, ";");
        if (a.SaturasiOksigen >= 0)
            fprintf(f, "%.1f;", a.SaturasiOksigen);
        else
            fprintf(f, ";");
        if (a.KadarGulaDarah >= 0)
            fprintf(f, "%d;", a.KadarGulaDarah);
        else
            fprintf(f, ";");
        if (a.BeratBadan >= 0)
            fprintf(f, "%.1f;", a.BeratBadan);
        else
            fprintf(f, ";");
        if (a.TinggiBadan >= 0)
            fprintf(f, "%d;", a.TinggiBadan);
        else
            fprintf(f, ";");
        if (a.KadarKolesterol >= 0)
            fprintf(f, "%d;", a.KadarKolesterol);
        else
            fprintf(f, ";");
        if (a.KadarKolesterolLDL >= 0)
            fprintf(f, "%d;", a.KadarKolesterolLDL);
        else
            fprintf(f, ";");
        if (a.Trombosit >= 0)
            fprintf(f, "%d", a.Trombosit);

        fprintf(f, "\n");
    }

    fclose(f);

    printf("Berhasil menyimpan data di folder %s!\n", folderPath);
}
