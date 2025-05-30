// save.c
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "user.h"
#include "denah.h"
#include "queue.h"
#include "save.h"
#include "dataperut.h"

void Save(const char *sourceFolder, const char *folderName, dataAkun akunData, Denah denah, DataPerutPasien DPP)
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
    SaveUser(folderName, akunData);
    SaveKonfig(folderName, denah, akunData, DPP);
    CopyStaticFiles(sourceFolder, folderName);
}

void SaveUser(const char *folderName, dataAkun akunData)
{
    // Path file CSV user.csv
    char filePath[256];
    snprintf(filePath, sizeof(filePath), "%s/user.csv", folderName);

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
        if (a.Trombosit >= 0)
            fprintf(f, "%d", a.Trombosit);

        fprintf(f, "\n");
    }

    fclose(f);

    printf("Berhasil menyimpan data di folder %s!\n", folderName);
}

void SaveKonfig(const char *folderName, Denah denah, dataAkun akunData, DataPerutPasien dataPerut)
{
    char filePath[256];
    snprintf(filePath, sizeof(filePath), "%s/config.txt", folderName);

    FILE *f = fopen(filePath, "w");
    if (!f)
    {
        perror("Gagal membuka config.txt");
        return;
    }

    // Baris 1: Ukuran denah
    fprintf(f, "%d %d\n", denah.panjang, denah.lebar);

    // Baris 2: Kapasitas ruangan dan antrian
    fprintf(f, "%d %d\n", denah.kapasitasRuang, ((denah.panjang == 0 && denah.lebar == 0) ? 0 : denah.grid[0][0].antrian.kapasitas));

    for (int i = 0; i < denah.panjang; i++)
    {
        for (int j = 0; j < denah.lebar; j++)
        {
            Ruangan r = denah.grid[i][j];

            // Jika tidak ada dokter, tulis "0"
            if (r.dokter == NULL || r.dokter->Id == 0)
            {
                fprintf(f, "0\n");
                continue;
            }

            // Tulis ID dokter
            fprintf(f, "%d", r.dokter->Id);

            // Tulis pasien dalam ruangan
            for (int k = 0; k < r.jumlahPasien; k++)
            {
                fprintf(f, " %d", r.pasien[k].Id);
            }

            // Cek antrian pasien
            if (r.antrian.length == 0 && r.jumlahPasien == 0)
            {
                fprintf(f, " 0");
            }
            else if (r.antrian.length > 0)
            {
                // Ada antrian, tulis semua ID pasien antrian
                int idx = r.antrian.head;
                for (int k = 0; k < r.antrian.length; k++)
                {
                    fprintf(f, " %d", r.antrian.pasien[idx]->Id);
                    idx = (idx + 1) % r.antrian.kapasitas;
                }
            }
            fprintf(f, "\n");
        }
    }

    // Inventory pasien
    int jumlah_pasien_inventory = 0;
    for (int i = 0; i < akunData.jumlah; i++)
    {
        Akun *pasien = &akunData.data[i];
        if (pasien->inventoryObat.jumlah > 0)
        {
            jumlah_pasien_inventory++;
        }
    }

    fprintf(f, "%d\n", jumlah_pasien_inventory);

    // Tulis pasien id dan list obat id dalam inventory
    for (int i = 0; i < akunData.jumlah; i++)
    {
        Akun *pasien = &akunData.data[i];
        if (pasien->inventoryObat.jumlah > 0)
        {
            fprintf(f, "%d", pasien->Id);
            for (int j = 0; j < pasien->inventoryObat.jumlah; j++)
            {
                fprintf(f, " %d", pasien->inventoryObat.data[j].id);
            }
            fprintf(f, "\n");
        }
    }

    fprintf(f, "%d\n", dataPerut.jumlah);  // Jumlah pasien yang punya isi perut

    for (int i = 0; i < dataPerut.jumlah; i++)
    {
        PerutPasien *entry = &dataPerut.data[i];
        fprintf(f, "%d", entry->IdPasien);

        while (!IsEmpty(entry->Perut))
        {
            Obat topObat;
            Pop(&entry->Perut, &topObat);
            fprintf(f, " %d", topObat.id);
        }
        if(i < dataPerut.jumlah - 1)
            fprintf(f, "\n");
    }

    fclose(f);
}

void CopyFile(const char *srcPath, const char *destPath)
{
    FILE *src = fopen(srcPath, "rb");
    if (!src)
    {
        perror("Gagal membuka file sumber");
        return;
    }

    FILE *dst = fopen(destPath, "wb");
    if (!dst)
    {
        perror("Gagal membuka file tujuan");
        fclose(src);
        return;
    }

    char buffer[1024];
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), src)) > 0)
    {
        fwrite(buffer, 1, bytes, dst);
    }

    fclose(src);
    fclose(dst);
}

void CopyStaticFiles(const char *sourceFolder, const char *targetFolder)
{
    char src[256], dst[256];

    snprintf(src, sizeof(src), "%s/obat.csv", sourceFolder);
    snprintf(dst, sizeof(dst), "%s/obat.csv", targetFolder);
    CopyFile(src, dst);

    snprintf(src, sizeof(src), "%s/penyakit.csv", sourceFolder);
    snprintf(dst, sizeof(dst), "%s/penyakit.csv", targetFolder);
    CopyFile(src, dst);

    snprintf(src, sizeof(src), "%s/obat_penyakit.csv", sourceFolder);
    snprintf(dst, sizeof(dst), "%s/obat_penyakit.csv", targetFolder);
    CopyFile(src, dst);
}