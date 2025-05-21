#include "load.h"
#include "denah.h"
#include "map.h"
#include "user.h"
#include "queue.h"
#include "obat.h"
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
    // Debug print
    printf("[DEBUG] readData: '%s'\n", dest);
}

void readDataPenyakit(const char *line, char *dest, int maxLen, int *pos)
{
    int i = 0;
    while (line[*pos] != ';' && line[*pos] != '\0' && line[*pos] != '\n' && i < maxLen - 1)
    {
        dest[i++] = line[(*pos)++];
    }
    dest[i] = '\0';
    if (line[*pos] == ';')
    {
        (*pos)++;
    }
}

void read_config(const char *filename, Denah *hospital, MapAkun *map)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("Gagal membuka file %s\n", filename);
        exit(1);
    }
    printf("[DEBUG] Membuka config: %s\n", filename);

    char line[256];
    int line_number = 0;
    int ruangan_count = 0;
    int kapasitasAntrian = 0;

    while (fgets(line, sizeof(line), file))
    {
        line[strcspn(line, "\n")] = '\0';
        line_number++;
        printf("[DEBUG] Line %d: %s\n", line_number, line);

        if (line_number == 1)
        {
            int i = 0;
            hospital->panjang = atoi(&line[i]);
            while (line[i] != ' ')
                i++;
            hospital->lebar = atoi(&line[i + 1]);
            printf("[DEBUG] Grid size: %d x %d\n", hospital->panjang, hospital->lebar);
            createGrid(hospital->panjang, hospital->lebar, &hospital->grid);
        }
        else if (line_number == 2)
        {
            int i = 0;
            hospital->kapasitasRuang = atoi(&line[i]);
            while (line[i] != ' ' && line[i] != '\0')
                i++;

            if (line[i] != '\0')
            {
                kapasitasAntrian = atoi(&line[i + 1]);
            }
            printf("[DEBUG] Kapasitas Ruang: %d, Kapasitas Antrian: %d\n", hospital->kapasitasRuang, kapasitasAntrian);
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

            // Inisialisasi antrian
            createQueue(&ruang->antrian);
            ruang->antrian.kapasitas = kapasitasAntrian;

            int pos = 0;
            int doctor_id = atoi(&line[pos]);
            if (doctor_id != 0)
            {
                ruang->dokter = mapGetAkun(map, doctor_id);
                if (ruang->dokter == NULL)
                {
                    printf("[DEBUG] Dokter dengan ID %d tidak ditemukan!\n", doctor_id);
                    continue;
                }
                else
                {
                    printf("[DEBUG] Ruangan %s: Dokter ID %d ditemukan\n", ruang->kode, doctor_id);
                }
            }
            while (line[pos] != ' ' && line[pos] != '\0')
                pos++;
            if (line[pos] == '\0')
                continue;
            pos++;

            // Alokasi memori untuk array pasien dalam ruangan
            ruang->pasien = malloc(hospital->kapasitasRuang * sizeof(Akun *));
            if (ruang->pasien == NULL)
            {
                printf("Gagal mengalokasikan memori untuk pasien\n");
                exit(1);
            }
            printf("[DEBUG] Ruangan %s: Alokasi memori pasien %d\n", ruang->kode, hospital->kapasitasRuang);

            int pasien_count = 0;

            // Proses pasien dalam ruangan
            while (line[pos] != '\0' && pasien_count < hospital->kapasitasRuang)
            {
                while (line[pos] == ' ')
                    pos++;
                if (line[pos] == '\0')
                    break;
                int pasien_id = atoi(&line[pos]);
                if (pasien_id != 0)
                {
                    Akun *pasien = mapGetAkun(map, pasien_id);
                    if (pasien != NULL)
                    {
                        ruang->pasien[pasien_count] = pasien;
                        pasien_count++;
                        printf("[DEBUG] Ruangan %s: Tambah pasien ID %d\n", ruang->kode, pasien_id);
                    }
                }
                while (line[pos] != ' ' && line[pos] != '\0')
                    pos++;
            }
            ruang->jumlahPasien = pasien_count;

            // Proses pasien dalam antrian (jika ada lebih dari kapasitas ruangan)
            while (line[pos] != '\0')
            {
                while (line[pos] == ' ')
                    pos++;
                if (line[pos] == '\0')
                    break;
                int pasien_id = atoi(&line[pos]);
                if (pasien_id != 0)
                {
                    Akun *pasien = mapGetAkun(map, pasien_id);
                    if (pasien != NULL)
                    {
                        enqueue(&ruang->antrian, pasien);
                        printf("[DEBUG] Ruangan %s: Tambah antrian pasien ID %d\n", ruang->kode, pasien_id);
                    }
                }
                while (line[pos] != ' ' && line[pos] != '\0')
                    pos++;
            }
        }
        // Proses informasi obat di inventory pasien
        else if (line_number >= 3 + hospital->panjang * hospital->lebar)
        {
            // Kode untuk memproses inventory obat bisa ditambahkan di sini
            // Biasanya ini dilakukan di fungsi terpisah
            printf("[DEBUG] Inventory line: %s\n", line);
        }
    }
    fclose(file);
    printf("[DEBUG] Selesai membaca config\n");
}

boolean loadData(dataAkun *da, const char *folder, MapAkun *mapAkun, Denah *hospital, dataPenyakit *daPenyakit, MapPenyakit *mapPenyakit, MapObat *mapObat, MapObatPenyakit *mapObatPenyakit)
{
    char path[256];
    snprintf(path, sizeof(path), "%s/user.csv", folder);

    FILE *file = fopen(path, "r");
    if (!file)
    {
        perror("Gagal membuka file");
        return false;
    }
    printf("[DEBUG] Membuka user.csv: %s\n", path);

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
            printf("[DEBUG] Realokasi dataAkun ke %d\n", da->kapasitas);
        }

        Akun akun;
        char buffer[100];

        // Baca ID
        readData(file, buffer, sizeof(buffer));
        if (feof(file))
            break; // Keluar jika sudah EOF
        akun.Id = atoi(buffer);
        printf("[DEBUG] Membaca akun ID: %d\n", akun.Id);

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
        akun.TinggiBadan = buffer[0] ? atof(buffer) : -1;

        readData(file, buffer, sizeof(buffer));
        akun.KadarKolesterol = buffer[0] ? atoi(buffer) : -1;

        readData(file, buffer, sizeof(buffer));
        akun.KadarKolesterolLDL = buffer[0] ? atoi(buffer) : -1;

        readData(file, buffer, sizeof(buffer));
        akun.Trombosit = buffer[0] ? atoi(buffer) : -1;

        // Menyimpan akun ke array dan meningkatkan jumlah
        da->data[da->jumlah++] = akun;

        // Insert akun ke dalam Map
        insertMapAkun(mapAkun, akun.Id, &da->data[da->jumlah - 1]);
        printf("[DEBUG] Akun ID %d dimasukkan ke MapAkun\n", akun.Id);

        // Cek apakah sudah mencapai EOF setelah membaca semua field
        int c = fgetc(file);
        if (c == EOF)
            break;

        // Jika bukan newline, kembalikan karakter ke stream
        if (c != '\n')
            ungetc(c, file);
    }

    fclose(file);
    printf("[DEBUG] Selesai membaca user.csv\n");

    // Setelah akun dimuat, muat data rumah sakit
    if (!loadHospitalData(hospital, folder, da, mapAkun))
    {
        printf("[DEBUG] Gagal loadHospitalData\n");
        return false;
    }

    // Setelah hospital, load data penyakit
    if (!loadDataPenyakit(daPenyakit, folder, mapPenyakit))
    {
        printf("[DEBUG] Gagal loadDataPenyakit\n");
        return false;
    }

    // Setelah penyakit, load data obat
    if (loadDataObat(daPenyakit, folder, mapObat) == false)
    {
        printf("[DEBUG] Gagal loadDataObat\n");
        return false;
    }

    // Setelah obat, load data obat penyakit
    if (loadDataObatPenyakit(daPenyakit, folder, mapObatPenyakit) == false)
    {
        printf("[DEBUG] Gagal loadDataObatPenyakit\n");
        return false;
    }

    return true;
}

boolean loadHospitalData(Denah *hospital, const char *folder, dataAkun *da, MapAkun *map)
{
    char path[256];
    snprintf(path, sizeof(path), "%s/config.txt", folder);

    printf("[DEBUG] loadHospitalData: %s\n", path);
    read_config(path, hospital, map);
    return true;
}

boolean loadDataPenyakit(dataPenyakit *daPenyakit, const char *folder, MapPenyakit *map)
{
    char path[256];
    snprintf(path, sizeof(path), "%s/penyakit.csv", folder);

    FILE *file = fopen(path, "r");
    if (!file)
    {
        perror("Gagal membuka file penyakit.csv");
        return false;
    }

    char line[512];
    fgets(line, sizeof(line), file); // Skip header baris pertama

    while (fgets(line, sizeof(line), file))
    {
        // Lewati baris kosong
        if (line[0] == '\n' || line[0] == '\r' || line[0] == '\0')
            continue;

        if (daPenyakit->jumlah == daPenyakit->kapasitas)
        {
            daPenyakit->kapasitas *= 2;
            daPenyakit->data = realloc(daPenyakit->data, daPenyakit->kapasitas * sizeof(Penyakit));
            if (!daPenyakit->data)
            {
                perror("Gagal realokasi memori penyakit");
                exit(EXIT_FAILURE);
            }
        }

        int pos = 0;
        char buf[100];
        Penyakit penyakit = {0}; // Inisialisasi ke 0

        readDataPenyakit(line, buf, sizeof(buf), &pos);
        if (buf[0] == '\0')
        {
            printf("[DEBUG] Baris penyakit kosong atau tidak valid, dilewati.\n");
            continue;
        }
        penyakit.Id = atoi(buf);

        readDataPenyakit(line, penyakit.NamaPenyakit, sizeof(penyakit.NamaPenyakit), &pos);

        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.SuhuTubuhMin = buf[0] ? atof(buf) : -1;
        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.SuhuTubuhMax = buf[0] ? atof(buf) : -1;

        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.TekananDarahSistolikMin = buf[0] ? atoi(buf) : -1;
        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.TekananDarahSistolikMax = buf[0] ? atoi(buf) : -1;

        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.TekananDarahDiastolikMin = buf[0] ? atoi(buf) : -1;
        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.TekananDarahDiastolikMax = buf[0] ? atoi(buf) : -1;

        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.DetakJantungMin = buf[0] ? atoi(buf) : -1;
        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.DetakJantungMax = buf[0] ? atoi(buf) : -1;

        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.SaturasiOksigenMin = buf[0] ? atof(buf) : -1;
        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.SaturasiOksigenMax = buf[0] ? atof(buf) : -1;

        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.KadarGulaDarahMin = buf[0] ? atoi(buf) : -1;
        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.KadarGulaDarahMax = buf[0] ? atoi(buf) : -1;

        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.BeratBadanMin = buf[0] ? atof(buf) : -1;
        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.BeratBadanMax = buf[0] ? atof(buf) : -1;

        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.TinggiBadanMin = buf[0] ? atoi(buf) : -1;
        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.TinggiBadanMax = buf[0] ? atoi(buf) : -1;

        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.KadarKolesterolMin = buf[0] ? atoi(buf) : -1;
        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.KadarKolesterolMax = buf[0] ? atoi(buf) : -1;

        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.TrombositMin = buf[0] ? atoi(buf) : -1;
        readDataPenyakit(line, buf, sizeof(buf), &pos);
        penyakit.TrombositMax = buf[0] ? atoi(buf) : -1;

        daPenyakit->data[daPenyakit->jumlah++] = penyakit;
        insertMapPenyakit(map, penyakit.Id, &daPenyakit->data[daPenyakit->jumlah - 1]);
        printf("[DEBUG] Penyakit ID %d (%s) dimuat\n", penyakit.Id, penyakit.NamaPenyakit);
    }

    fclose(file);
    return true;
}

boolean loadDataObat(dataPenyakit *daPenyakit, const char *folder, MapObat *mapObat)
{
    char path[256];
    snprintf(path, sizeof(path), "%s/obat.csv", folder);

    FILE *file = fopen(path, "r");
    if (!file)
    {
        perror("Gagal membuka file obat.csv");
        return false;
    }

    char line[256];
    fgets(line, sizeof(line), file); // skip header

    while (fgets(line, sizeof(line), file))
    {
        if (line[0] == '\n' || line[0] == '\r' || line[0] == '\0')
            continue;

        int pos = 0;
        char buf[100];
        Obat obat = {0};

        // Ambil obat_id
        int i = 0;
        while (line[pos] != ';' && line[pos] != '\0' && line[pos] != '\n' && i < 99)
            buf[i++] = line[pos++];
        buf[i] = '\0';
        obat.id = atoi(buf);

        if (line[pos] == ';')
            pos++;

        // Ambil nama_obat
        i = 0;
        while (line[pos] != ';' && line[pos] != '\0' && line[pos] != '\n' && i < 63)
            obat.nama[i++] = line[pos++];
        obat.nama[i] = '\0';

        // Masukkan ke map
        insertMapObat(mapObat, obat.id, &obat);
        // printf("[DEBUG] Obat ID %d (%s) dimuat\n", obat.id, obat.nama);
    }

    fclose(file);
    return true;
}

boolean loadDataObatPenyakit(dataPenyakit *daPenyakit, const char *folder, MapObatPenyakit *mapObatPenyakit)
{
    char path[256];
    snprintf(path, sizeof(path), "%s/obat_penyakit.csv", folder);

    FILE *file = fopen(path, "r");
    if (!file)
    {
        perror("Gagal membuka file obat_penyakit.csv");
        return false;
    }

    char line[256];
    fgets(line, sizeof(line), file); // skip header

    while (fgets(line, sizeof(line), file))
    {
        if (line[0] == '\n' || line[0] == '\r' || line[0] == '\0')
            continue;

        int pos = 0;
        char buf[100];
        ObatPenyakit op = {0};

        // Ambil obat_id
        int i = 0;
        while (line[pos] != ';' && line[pos] != '\0' && line[pos] != '\n' && i < 99)
            buf[i++] = line[pos++];
        buf[i] = '\0';
        op.obat.id = atoi(buf);

        if (line[pos] == ';')
            pos++;

        // Ambil penyakit_id
        i = 0;
        while (line[pos] != ';' && line[pos] != '\0' && line[pos] != '\n' && i < 99)
            buf[i++] = line[pos++];
        buf[i] = '\0';
        op.penyakit.Id = atoi(buf);

        if (line[pos] == ';')
            pos++;

        // Ambil urutan_minum
        i = 0;
        while (line[pos] != ';' && line[pos] != '\0' && line[pos] != '\n' && i < 99)
            buf[i++] = line[pos++];
        buf[i] = '\0';
        op.urutan_minum = atoi(buf);

        // Masukkan ke map, gunakan kombinasi unik misal: key = obat_id*1000 + penyakit_id
        int key = op.obat.id * 1000 + op.penyakit.Id;
        insertMapObatPenyakit(mapObatPenyakit, key, &op);
        // printf("[DEBUG] Relasi Obat %d - Penyakit %d urutan %d dimuat\n", op.obat.id, op.penyakit.Id, op.urutan_minum);
    }

    fclose(file);
    return true;
}