#include "load.h"
#include "denah.h"
#include "map.h"
#include "user.h"
#include "queue.h"
#include <stdio.h>

void readData(FILE *file, char *dest, int maxLen)
{
    int i = 0;
    char c;
    while ((c = fgetc(file)) != EOF && c != ';' && c != '\n' && i < maxLen - 1)
    {
        dest[i++] = c;
    }
    dest[i] = '\0';

    if (c != ';' && c != '\n' && c != EOF)
    {
        ungetc(c, file);
    }
}

void read_config(const char *filename, Denah *hospital, Map *map)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("Gagal membuka file %s\n", filename);
        exit(1);
    }

    char line[256];
    int line_number = 0;
    int ruangan_count = 0;

    while (fgets(line, sizeof(line), file))
    {
        line[strcspn(line, "\n")] = '\0';
        line_number++;

        if (line_number == 1)
        {
            int i = 0;
            hospital->panjang = atoi(&line[i]);
            while (line[i] != ' ')
                i++;
            hospital->lebar = atoi(&line[i + 1]);

            createGrid(hospital->panjang, hospital->lebar, &hospital->grid);
        }
        else if (line_number == 2)
        {
            hospital->kapasitasRuang = atoi(line);
        }
        else if (line_number >= 3 && line_number < 3 + hospital->panjang * hospital->lebar)
        {
            int idx = ruangan_count++;
            int i = idx / hospital->lebar;
            int j = idx % hospital->lebar;

            Ruangan *ruang = &hospital->grid[i][j];
            ruang->dokter = NULL;
            ruang->pasien = NULL;
            ruang->jumlahPasien = 0;
            sprintf(ruang->kode, "%c%d", 'A' + i, j + 1);

            int pos = 0;
            int doctor_id = atoi(&line[pos]);
            if (doctor_id != 0)
            {
                ruang->dokter = mapGet(map, doctor_id);
                if (ruang->dokter == NULL)
                {
                    printf("Dokter dengan ID %d tidak ditemukan!\n", doctor_id);
                    continue;
                }
            }

            while (line[pos] != ' ' && line[pos] != '\0')
                pos++;
            if (line[pos] == '\0')
                continue;
            pos++;

            ruang->pasien = malloc(hospital->kapasitasRuang * sizeof(Akun *));
            int pasien_count = 0;

            while (line[pos] != '\0')
            {
                while (line[pos] == ' ')
                    pos++;
                if (line[pos] == '\0')
                    break;

                int pasien_id = atoi(&line[pos]);
                if (pasien_id != 0)
                {
                    ruang->pasien[pasien_count] = mapGet(map, pasien_id);
                    pasien_count++;
                }

                while (line[pos] != ' ' && line[pos] != '\0')
                    pos++;
            }

            ruang->jumlahPasien = pasien_count;
        }
    }

    fclose(file);
}

boolean loadData(dataAkun *da, const char *folder, Map *map, Denah *hospital, dataPenyakit *daPenyakit){
    char path[256];
    snprintf(path, sizeof(path), "%s/user.csv", folder);

    FILE *file = fopen(path, "r");
    if (!file)
    {
        perror("Gagal membuka file");
        return false;
    }

    char temp[256];
    fgets(temp, sizeof(temp), file); // Skip header

    while (1)
    {
        if (da->jumlah == da->kapasitas)
        {
            da->kapasitas *= 2;
            da->data = realloc(da->data, da->kapasitas * sizeof(Akun));
            if (!da->data)
            {
                perror("Gagal realokasi memori");
                exit(EXIT_FAILURE);
            }
        }

        Akun akun;
        char buffer[100];

        // Baca ID
        readData(file, buffer, sizeof(buffer));
        if (feof(file))
            break; // Keluar jika sudah EOF
        akun.Id = atoi(buffer);

        readData(file, akun.Username, sizeof(akun.Username));
        readData(file, akun.Password, sizeof(akun.Password));
        readData(file, akun.Role, sizeof(akun.Role));
        readData(file, akun.RiwayatPenyakit, sizeof(akun.RiwayatPenyakit));

        readData(file, buffer, sizeof(buffer));
        akun.SuhuTubuh = buffer[0] ? atof(buffer) : -1;

        readData(file, buffer, sizeof(buffer));
        akun.TekananDarahSistolik = buffer[0] ? atoi(buffer) : -1;

        readData(file, buffer, sizeof(buffer));
        akun.TekananDarahDiastolik = buffer[0] ? atoi(buffer) : -1;

        readData(file, buffer, sizeof(buffer));
        akun.DetakJantung = buffer[0] ? atoi(buffer) : -1;

        readData(file, buffer, sizeof(buffer));
        akun.SaturasiOksigen = buffer[0] ? atof(buffer) : -1;

        readData(file, buffer, sizeof(buffer));
        akun.KadarGulaDarah = buffer[0] ? atoi(buffer) : -1;

        readData(file, buffer, sizeof(buffer));
        akun.BeratBadan = buffer[0] ? atof(buffer) : -1;

        readData(file, buffer, sizeof(buffer));
        akun.TinggiBadan = buffer[0] ? atoi(buffer) : -1;

        readData(file, buffer, sizeof(buffer));
        akun.KadarKolesterol = buffer[0] ? atoi(buffer) : -1;

        readData(file, buffer, sizeof(buffer));
        akun.KadarKolesterolLDL = buffer[0] ? atoi(buffer) : -1;

        readData(file, buffer, sizeof(buffer));
        akun.Trombosit = buffer[0] ? atoi(buffer) : -1;

        // Menyimpan akun ke array dan meningkatkan jumlah
        da->data[da->jumlah++] = akun;

        // Insert akun ke dalam Map
        insertMap(map, akun.Id, &da->data[da->jumlah - 1]);

        // Cek apakah sudah mencapai EOF setelah membaca semua field
        int c = fgetc(file);
        if (c == EOF)
            break;

        // Jika bukan newline, kembalikan karakter ke stream
        if (c != '\n')
            ungetc(c, file);
    }

    fclose(file);

    // Setelah akun dimuat, muat data rumah sakit
    if (!loadHospitalData(hospital, folder, da, map))
    {
        return false;
    }

    // Setelah hospital, load data penyakit 
    if (!loadDataPenyakit(daPenyakit, folder, map))
    {
        return false;
    }
    return true;

    return true;
}

boolean loadHospitalData(Denah *hospital, const char *folder, dataAkun *da, Map *map)
{
    char path[256];
    snprintf(path, sizeof(path), "%s/config.txt", folder);

    read_config(path, hospital, map);
    createQueue(&hospital->grid[0][0].antrian);
    return true;
}

boolean loadDataPenyakit(dataPenyakit *daPenyakit, const char *folder, Map *map) {
    char path[256];
    snprintf(path, sizeof(path), "%s/penyakit.csv", folder);

    FILE *file = fopen(path, "r");
    if (!file) {
        perror("Gagal membuka file");
        return false;
    }

    char temp[256];
    fgets(temp, sizeof(temp), file); // Skip header

    while (1) {
        if (daPenyakit->jumlah == daPenyakit->kapasitas) {
            daPenyakit->kapasitas *= 2;
            daPenyakit->data = realloc(daPenyakit->data, daPenyakit->kapasitas * sizeof(Penyakit));
            if (!daPenyakit->data) {
                perror("Gagal realokasi memori");
                exit(EXIT_FAILURE);
            }
        }

        Penyakit penyakit;
        char buffer[100];

        // Baca ID
        readData(file, buffer, sizeof(buffer));
        if (feof(file)) break; // Keluar jika sudah EOF
        penyakit.Id = atoi(buffer);
        
        // Baca nama penyakit
        readData(file, penyakit.NamaPenyakit, sizeof(penyakit.NamaPenyakit));

        // Baca suhu tubuh min
        readData(file, buffer, sizeof(buffer));
        penyakit.SuhuTubuhMin = buffer[0] ? atof(buffer) : -1;

        // Baca suhu tubuh max
        readData(file, buffer, sizeof(buffer));
        penyakit.SuhuTubuhMax = buffer[0] ? atof(buffer) : -1;

        // Baca tekanan darah sistolik min
        readData(file, buffer, sizeof(buffer));
        penyakit.TekananDarahSistolikMin = buffer[0] ? atoi(buffer) : -1;

        // Baca tekanan darah sistolik max
        readData(file, buffer, sizeof(buffer));
        penyakit.TekananDarahSistolikMax = buffer[0] ? atoi(buffer) : -1;

        // Baca tekanan darah diastolik min
        readData(file, buffer, sizeof(buffer));
        penyakit.TekananDarahDiastolikMin = buffer[0] ? atoi(buffer) : -1;

        // Baca tekanan darah diastolik max
        readData(file, buffer, sizeof(buffer));
        penyakit.TekananDarahDiastolikMax = buffer[0] ? atoi(buffer) : -1;

        // Baca detak jantung min
        readData(file, buffer, sizeof(buffer));
        penyakit.DetakJantungMin = buffer[0] ? atoi(buffer) : -1;

        // Baca detak jantung max
        readData(file, buffer, sizeof(buffer));
        penyakit.DetakJantungMax = buffer[0] ? atoi(buffer) : -1;

        // Baca saturasi oksigen min
        readData(file, buffer, sizeof(buffer));
        penyakit.SaturasiOksigenMin = buffer[0] ? atof(buffer) : -1;

        // Baca saturasi oksigen max
        readData(file, buffer, sizeof(buffer));
        penyakit.SaturasiOksigenMax = buffer[0] ? atof(buffer) : -1;

        // Baca kadar gula darah min
        readData(file, buffer, sizeof(buffer));
        penyakit.KadarGulaDarahMin = buffer[0] ? atoi(buffer) : -1;

        // Baca kadar gula darah max
        readData(file, buffer, sizeof(buffer));
        penyakit.KadarGulaDarahMax = buffer[0] ? atoi(buffer) : -1;

        // Baca kadar berat badan min
        readData(file, buffer, sizeof(buffer));
        penyakit.BeratBadanMin = buffer[0] ? atof(buffer) : -1;

        // Baca kadar berat badan max
        readData(file, buffer, sizeof(buffer));
        penyakit.BeratBadanMax = buffer[0] ? atof(buffer) : -1;

        // Baca kadar tinggi badan min
        readData(file, buffer, sizeof(buffer));
        penyakit.TinggiBadanMin = buffer[0] ? atoi(buffer) : -1;

        // Baca kadar tinggi badan max
        readData(file, buffer, sizeof(buffer));
        penyakit.TinggiBadanMax = buffer[0] ? atoi(buffer) : -1;

        // Baca kadar kadar kolesterol min
        readData(file, buffer, sizeof(buffer));
        penyakit.KadarKolesterolMin = buffer[0] ? atoi(buffer) : -1;

        // Baca kadar kadar kolesterol max
        readData(file, buffer, sizeof(buffer));
        penyakit.KadarKolesterolMax = buffer[0] ? atoi(buffer) : -1;

        // Baca kadar kadar trombosit min
        readData(file, buffer, sizeof(buffer));
        penyakit.TrombositMin = buffer[0] ? atoi(buffer) : -1;

        // Baca kadar kadar trombosit max
        readData(file, buffer, sizeof(buffer));
        penyakit.TrombositMax = buffer[0] ? atoi(buffer) : -1;

        // Menyimpan akun ke array dan meningkatkan jumlah
        daPenyakit->data[daPenyakit->jumlah++] = penyakit;

        // Insert akun ke dalam Map
        insertMap(map, penyakit.Id, &daPenyakit->data[daPenyakit->jumlah - 1]);

        // Cek apakah sudah mencapai EOF setelah membaca semua field
        int c = fgetc(file);
        if (c == EOF) break;
        
        // Jika bukan newline, kembalikan karakter ke stream
        if (c != '\n') ungetc(c, file);
    }

    fclose(file);
}