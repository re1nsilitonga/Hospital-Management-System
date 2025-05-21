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

void read_config(const char *filename, Denah *hospital, MapAkun *map, dataObat *data_obat)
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
    int kapasitasAntrian = 0;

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
            int i = 0;
            hospital->kapasitasRuang = atoi(&line[i]);
            while (line[i] != ' ' && line[i] != '\0')
                i++;

            if (line[i] != '\0')
            {
                kapasitasAntrian = atoi(&line[i + 1]);
            }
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
            snprintf(ruang->kode, sizeof(ruang->kode), "%c%d", 'A' + i, j + 1);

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
                    continue;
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
                    }
                }
                while (line[pos] != ' ' && line[pos] != '\0')
                    pos++;
            }
        }
        // Proses informasi obat di inventory pasien
        else if (line_number >= 3 + hospital->panjang * hospital->lebar)
        {
            static int jumlah_pasien_inventory = -1; // diset saat baris pertama inventory terbaca
            static int baris_inventory_diproses = 0;

            if (jumlah_pasien_inventory == -1)
            {
                // Baris pertama bagian inventory (baris 9)
                jumlah_pasien_inventory = atoi(line);
            }
            else if (baris_inventory_diproses < jumlah_pasien_inventory)
            {
                int pos = 0;

                // Ambil ID pasien
                int pasien_id = atoi(&line[pos]);
                while (line[pos] != ' ' && line[pos] != '\0')
                    pos++;
                while (line[pos] == ' ')
                    pos++;

                Akun *pasien = mapGetAkun(map, pasien_id);
                if (pasien == NULL)
                {
                    baris_inventory_diproses++;
                    return;
                }

                // Inisialisasi inventory pasien (array of Obat*)
                pasien->inventoryObat = malloc(10 * sizeof(Obat *)); // kapasitas awal
                pasien->jumlahObat = 0;

                // Baca ID obat satu per satu
                while (line[pos] != '\0')
                {
                    while (line[pos] == ' ')
                        pos++;
                    if (line[pos] == '\0')
                        break;

                    int obat_id = atoi(&line[pos]);
                    while (line[pos] != ' ' && line[pos] != '\0')
                        pos++;

                    // Cari pointer ke obat dari master dataObat
                    for (int k = 0; k < data_obat->jumlah; k++)
                    {
                        if (data_obat->data[k].id == obat_id)
                        {
                            pasien->inventoryObat[pasien->jumlahObat++] = &data_obat->data[k];
                            break;
                        }
                    }
                }

                baris_inventory_diproses++;
            }
        }
    }
    fclose(file);
}

boolean loadData(
    dataAkun *da,
    const char *folder,
    MapAkun *mapAkun,
    Denah *hospital,
    dataPenyakit *daPenyakit,
    MapPenyakit *mapPenyakit,
    dataObat *daObat,
    MapObat *mapObat,
    dataObatPenyakit *daObatPenyakit,
    MapObatPenyakit *mapObatPenyakit)
{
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

        // Cek apakah sudah mencapai EOF setelah membaca semua field
        int c = fgetc(file);
        if (c == EOF)
            break;

        // Jika bukan newline, kembalikan karakter ke stream
        if (c != '\n')
            ungetc(c, file);
    }

    fclose(file);

    // Setelah akun dimuat, load data obat
    if (loadDataObat(daObat, folder, mapObat) == false)
    {
        return false;
    }

    // Setelah data obat, load data rumah sakit
    if (!loadHospitalData(hospital, folder, da, mapAkun, daObat))
    {
        return false;
    }

    // Setelah data rumah sakit, load data penyakit
    if (!loadDataPenyakit(daPenyakit, folder, mapPenyakit))
    {
        return false;
    }

    // Setelah data penyakit, load data obat penyakit
    if (loadDataObatPenyakit(daObatPenyakit, folder, mapObatPenyakit) == false)
    {
        return false;
    }

    return true;
}

boolean loadHospitalData(Denah *hospital, const char *folder, dataAkun *da, MapAkun *map, dataObat *data_obat)
{
    char path[256];
    snprintf(path, sizeof(path), "%s/config.txt", folder);

    read_config(path, hospital, map, data_obat);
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
    }

    fclose(file);
    return true;
}

boolean loadDataObat(dataObat *daObat, const char *folder, MapObat *mapObat)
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

        if (daObat->jumlah == daObat->kapasitas)
        {
            daObat->kapasitas *= 2;
            daObat->data = realloc(daObat->data, daObat->kapasitas * sizeof(Obat));
            if (!daObat->data)
            {
                perror("Gagal realokasi memori obat");
                exit(EXIT_FAILURE);
            }
        }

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

        daObat->data[daObat->jumlah++] = obat;
        insertMapObat(mapObat, obat.id, &daObat->data[daObat->jumlah - 1]);
    }

    fclose(file);
    return true;
}

boolean loadDataObatPenyakit(dataObatPenyakit *daObatPenyakit, const char *folder, MapObatPenyakit *mapObatPenyakit)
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

        if (daObatPenyakit->jumlah == daObatPenyakit->kapasitas)
        {
            daObatPenyakit->kapasitas *= 2;
            daObatPenyakit->data = realloc(daObatPenyakit->data, daObatPenyakit->kapasitas * sizeof(ObatPenyakit));
            if (!daObatPenyakit->data)
            {
                perror("Gagal realokasi memori obat-penyakit");
                exit(EXIT_FAILURE);
            }
        }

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

        daObatPenyakit->data[daObatPenyakit->jumlah++] = op;
        int key = op.obat.id * 1000 + op.penyakit.Id;
        insertMapObatPenyakit(mapObatPenyakit, key, &daObatPenyakit->data[daObatPenyakit->jumlah - 1]);
    }

    fclose(file);
    return true;
}