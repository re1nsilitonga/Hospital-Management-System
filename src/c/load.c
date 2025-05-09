#include "load.h"
#include "denah.h"
#include "map.h"
#include "user.h"

void readData(FILE *file, char *dest, int maxLen) {
    int i = 0;
    char c;
    while ((c = fgetc(file)) != EOF && c != ';' && c != '\n' && i < maxLen - 1) {
        dest[i++] = c;
    }
    dest[i] = '\0';

    if (c != ';' && c != '\n' && c != EOF) {
        ungetc(c, file);
    }
}

boolean loadData(dataAkun *da, const char *folder, Map *map, Denah *hospital) {
    char path[256];
    snprintf(path, sizeof(path), "%s/user.csv", folder);

    FILE *file = fopen(path, "r");
    if (!file) {
        perror("Gagal membuka file");
        return false;
    }

    char temp[256];
    fgets(temp, sizeof(temp), file); // Skip header

    while (1) {
        if (da->jumlah == da->kapasitas) {
            da->kapasitas *= 2;
            da->data = realloc(da->data, da->kapasitas * sizeof(Akun));
            if (!da->data) {
                perror("Gagal realokasi memori");
                exit(EXIT_FAILURE);
            }
        }

        Akun akun;
        char buffer[100];

        // Baca ID
        readData(file, buffer, sizeof(buffer));
        if (feof(file)) break; // Keluar jika sudah EOF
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
        if (c == EOF) break;
        
        // Jika bukan newline, kembalikan karakter ke stream
        if (c != '\n') ungetc(c, file);
    }

    fclose(file);

    // Setelah akun dimuat, muat data rumah sakit
    if (!loadHospitalData(hospital, folder, da, map)) {
        return false;
    }

    return true;
}

boolean loadHospitalData(Denah *hospital, const char *folder, dataAkun *da, Map *map) {
    char path[256];
    snprintf(path, sizeof(path), "%s/config.txt", folder);

    FILE *file = fopen(path, "r");
    if (!file) {
        perror("Gagal membuka file");
        return false;
    }

    char temp[256];

    // Membaca ukuran denah rumah sakit
    readData(file, temp, sizeof(temp)); 
    int panjang = 0, lebar = 0;
    int index = 0;
    while (temp[index] != ' ' && temp[index] != '\0') {
        panjang = panjang * 10 + (temp[index++] - '0');
    }
    index++;
    while (temp[index] != '\0') {
        lebar = lebar * 10 + (temp[index++] - '0');
    }
    hospital->panjang = panjang;
    hospital->lebar = lebar;

    // Inisialisasi grid
    hospital->grid = malloc(hospital->panjang * sizeof(Ruangan*));
    for (int i = 0; i < hospital->panjang; ++i) {
        hospital->grid[i] = malloc(hospital->lebar * sizeof(Ruangan));
    }

    // Membaca kapasitas ruang
    readData(file, temp, sizeof(temp)); // Contoh: "3"
    int kapasitasRuang = 0;
    index = 0;
    while (temp[index] != '\0') {
        kapasitasRuang = kapasitasRuang * 10 + (temp[index++] - '0');
    }
    hospital->kapasitasRuang = kapasitasRuang;

    // Membaca data ruangan
    for (int i = 0; i < hospital->panjang; ++i) {
        for (int j = 0; j < hospital->lebar; ++j) {
            readData(file, temp, sizeof(temp)); // Contoh: "5 1 2 3"
            Ruangan *ruangan = &hospital->grid[i][j];

            // Set kode ruangan: kolom = huruf, baris = angka (A1, B1, dst.)
            char kolom = 'A' + j;
            snprintf(ruangan->kode, sizeof(ruangan->kode), "%c%d", kolom, i + 1);

            // Parsing dokter + pasien dari satu baris
            index = 0;

            // Ambil ID dokter
            int dokterId = 0;
            while (temp[index] != ' ' && temp[index] != '\0') {
                dokterId = dokterId * 10 + (temp[index++] - '0');
            }
            if (dokterId == 0) {
                // Tidak ada dokter, ruangan kosong
                ruangan->dokter = NULL;
                ruangan->pasien = NULL;
                ruangan->jumlahPasien = 0;
                continue;
            }

            ruangan->dokter = mapGet(map, dokterId);

            // Lewati spasi
            if (temp[index] == ' ') index++;

            // Alokasi array pasien
            ruangan->pasien = malloc(hospital->kapasitasRuang * sizeof(Akun*));
            ruangan->jumlahPasien = 0;

            // Ambil ID pasien satu per satu
            while (temp[index] != '\0') {
                int pasienId = 0;
                while (temp[index] != ' ' && temp[index] != '\0') {
                    pasienId = pasienId * 10 + (temp[index++] - '0');
                }

                Akun *pasien = mapGet(map, pasienId);

                if (pasien != NULL) {
                    ruangan->pasien[ruangan->jumlahPasien++] = pasien;
                }

                if (temp[index] == ' ') index++;
            }
        }
    }

    fclose(file);
    return true;
}