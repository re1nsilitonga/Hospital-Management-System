#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "diagnosis.h"
#include "auth.h"
#include "daftarcheckup.h"

int stringEquals(const char *a, const char *b) {
    int i = 0;
    for (i = 0; a[i] != '\0' || b[i] != '\0'; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}

void copyString(char *dest, const char *src) {
    int i = 0;
    for (i = 0; src[i] != '\0'; i++) {
        dest[i] = src[i];
    }
    dest[i] = '\0';
}

float parse_float(char *s) {
    float res = 0.0f;
    float frac_part = 0.1f;
    int sign = 1;
    int i = 0;
    boolean decimal_found = false;

    if (s == NULL) {
        return 0.0f;
    }

    if (s[0] == '-') {
        sign = -1;
        i = 1;
    } else if (s[0] == '+') {
        i = 1;
    }

    for (; s[i] != '\0'; i++) {
        if (s[i] == '.') {
            decimal_found = true;
            continue;
        }
        if (s[i] >= '0' && s[i] <= '9') {
            if (!decimal_found) {
                res = res * 10.0f + (float)(s[i] - '0');
            } else {
                res = res + (float)(s[i] - '0') * frac_part;
                frac_part *= 0.1f;
            }
        } else {
            break;
        }
    }
    return res * sign;
}

int parse_int(char *s) {
    int res = 0;
    int sign = 1;
    int i = 0;

    if (s == NULL) {
        return 0;
    }

    if (s[0] == '-') {
        sign = -1;
        i = 1;
    } else if (s[0] == '+') {
        i = 1;
    }

    for (; s[i] != '\0'; i++) {
        if (s[i] >= '0' && s[i] <= '9') {
            res = res * 10 + (s[i] - '0');
        } else {
            break;
        }
    }
    return res * sign;
}

boolean parsePenyakitCSVLine(char *line, Penyakit *p) {
    int char_idx = 0;
    int field_idx = 0;
    char temp_field[100];
    int temp_field_idx = 0;

    int len = 0;
    for (len = 0; line[len] != '\0'; len++);
    if (len > 0 && line[len - 1] == '\n') {
        line[len - 1] = '\0';
    }

    for (char_idx = 0; line[char_idx] != '\0' && field_idx < 21; char_idx++) {
        temp_field_idx = 0;
        for (; line[char_idx] != ',' && line[char_idx] != '\0' && temp_field_idx < 99; char_idx++) {
            temp_field[temp_field_idx++] = line[char_idx];
        }
        temp_field[temp_field_idx] = '\0';

        switch (field_idx) {
            case 0:  copyString(p->NamaPenyakit, temp_field); break;
            case 1:  p->SuhuTubuhMin = parse_float(temp_field); break;
            case 2:  p->SuhuTubuhMax = parse_float(temp_field); break;
            case 3:  p->TekananDarahSistolikMin = parse_int(temp_field); break;
            case 4:  p->TekananDarahSistolikMax = parse_int(temp_field); break;
            case 5:  p->TekananDarahDiastolikMin = parse_int(temp_field); break;
            case 6:  p->TekananDarahDiastolikMax = parse_int(temp_field); break;
            case 7:  p->DetakJantungMin = parse_int(temp_field); break;
            case 8:  p->DetakJantungMax = parse_int(temp_field); break;
            case 9:  p->SaturasiOksigenMin = parse_float(temp_field); break;
            case 10: p->SaturasiOksigenMax = parse_float(temp_field); break;
            case 11: p->KadarGulaDarahMin = parse_float(temp_field); break;
            case 12: p->KadarGulaDarahMax = parse_float(temp_field); break;
            case 13: p->BeratBadanMin = parse_float(temp_field); break;
            case 14: p->BeratBadanMax = parse_float(temp_field); break;
            case 15: p->TinggiBadanMin = parse_int(temp_field); break;
            case 16: p->TinggiBadanMax = parse_int(temp_field); break;
            case 17: p->KadarKolesterolMin = parse_int(temp_field); break;
            case 18: p->KadarKolesterolMax = parse_int(temp_field); break;
            case 19: p->TrombositMin = parse_int(temp_field); break;
            case 20: p->TrombositMax = parse_int(temp_field); break;
            default: break;
        }

        if (line[char_idx] == ',') {
            continue;
        }
        if (line[char_idx] == '\0') {
            field_idx++;
            break;
        }
        field_idx++;
    }
    return (field_idx == 21);
}

boolean isDiagnosis(Akun *pasien) {
    if (pasien == NULL) return false;
    
    return strlen(pasien->RiwayatPenyakit) > 0 &&
           strcmp(pasien->RiwayatPenyakit, "Tidak ada diagnosis yang cocok") != 0 &&
           strcmp(pasien->RiwayatPenyakit, "Tidak ada diagnosis (file penyakit.csv tidak ditemukan)") != 0;
}


void diagnosis(dataAkun *da, MapAkun *akunMap, Akun *CurrentUser, Denah *hospital, DoctorQueueMap *doctorQueues) {
    if (!stringEquals(CurrentUser->Role, "dokter")) {
        printf("Akses ditolak! Fitur ini hanya untuk dokter.\n");
        return;
    }

    int doctorId = CurrentUser->Id;
    LinkedListQueue *doctorQueue = (LinkedListQueue *)mapGet(&(doctorQueues->doctorQueues), doctorId);

    if (doctorQueue == NULL || isLinkedListQueueEmpty(doctorQueue)) {
        printf("Antrian pasien Anda kosong.\n");
        return;
    }

    Akun *pasienToDiagnose = peekLinkedListQueue(doctorQueue);
    if (pasienToDiagnose == NULL) {
        printf("Gagal mengambil pasien dari antrian.\n");
        return;
    }

    printf("Mendiagnosa pasien: %s (ID: %d)\n", pasienToDiagnose->Username, pasienToDiagnose->Id);
    printf("Data Pasien:\n");
    printf("  Suhu Tubuh: %.1f C\n", pasienToDiagnose->SuhuTubuh);
    printf("  Tekanan Darah: %d/%d mmHg\n", pasienToDiagnose->TekananDarahSistolik, pasienToDiagnose->TekananDarahDiastolik);
    printf("  Detak Jantung: %d bpm\n", pasienToDiagnose->DetakJantung);
    printf("  Saturasi Oksigen: %.1f%%\n", pasienToDiagnose->SaturasiOksigen);
    printf("  Kadar Gula Darah: %d mg/dL\n", pasienToDiagnose->KadarGulaDarah);
    printf("  Berat Badan: %.1f kg\n", pasienToDiagnose->BeratBadan);
    printf("  Tinggi Badan: %d cm\n", pasienToDiagnose->TinggiBadan);
    printf("  Kadar Kolesterol: %d mg/dL\n", pasienToDiagnose->KadarKolesterol);
    printf("  Kadar Kolesterol LDL: %d mg/dL\n", pasienToDiagnose->KadarKolesterolLDL);
    printf("  Trombosit: %d x10^3/uL\n", pasienToDiagnose->Trombosit);

    FILE *file_penyakit = fopen("penyakit.csv", "r");
    if (file_penyakit == NULL) {
        fprintf(stderr, "Gagal membuka file penyakit.csv\n");
        copyString(pasienToDiagnose->RiwayatPenyakit, "Tidak ada diagnosis (file penyakit.csv tidak ditemukan)");
        return;
    }

    char line[500];
    boolean found_diagnosis = false;

    fgets(line, sizeof(line), file_penyakit);

    while (fgets(line, sizeof(line), file_penyakit) != NULL) {
        Penyakit p;
        if (!parsePenyakitCSVLine(line, &p)) {
            fprintf(stderr, "Error parsing line: %s", line);
            continue;
        }

        if (pasienToDiagnose->SuhuTubuh >= p.SuhuTubuhMin && pasienToDiagnose->SuhuTubuh <= p.SuhuTubuhMax &&
            pasienToDiagnose->TekananDarahSistolik >= p.TekananDarahSistolikMin && pasienToDiagnose->TekananDarahSistolik <= p.TekananDarahSistolikMax &&
            pasienToDiagnose->TekananDarahDiastolik >= p.TekananDarahDiastolikMin && pasienToDiagnose->TekananDarahDiastolik <= p.TekananDarahDiastolikMax &&
            pasienToDiagnose->DetakJantung >= p.DetakJantungMin && pasienToDiagnose->DetakJantung <= p.DetakJantungMax &&
            pasienToDiagnose->SaturasiOksigen >= p.SaturasiOksigenMin && pasienToDiagnose->SaturasiOksigen <= p.SaturasiOksigenMax &&
            pasienToDiagnose->KadarGulaDarah >= p.KadarGulaDarahMin && pasienToDiagnose->KadarGulaDarah <= p.KadarGulaDarahMax &&
            pasienToDiagnose->BeratBadan >= p.BeratBadanMin && pasienToDiagnose->BeratBadan <= p.BeratBadanMax &&
            pasienToDiagnose->TinggiBadan >= p.TinggiBadanMin && pasienToDiagnose->TinggiBadan <= p.TinggiBadanMax &&
            pasienToDiagnose->KadarKolesterol >= p.KadarKolesterolMin && pasienToDiagnose->KadarKolesterol <= p.KadarKolesterolMax &&
            pasienToDiagnose->Trombosit >= p.TrombositMin && pasienToDiagnose->Trombosit <= p.TrombositMax
        ) {
            copyString(pasienToDiagnose->RiwayatPenyakit, p.NamaPenyakit);
            printf("%s terdiagnosa penyakit %s.\n", pasienToDiagnose->Username, p.NamaPenyakit);
            found_diagnosis = true;
            break;
        }
    }
    fclose(file_penyakit);

    if (!found_diagnosis) {
        copyString(pasienToDiagnose->RiwayatPenyakit, "Tidak ada diagnosis yang cocok");
        printf("%s tidak terdiagnosis penyakit yang cocok dengan data yang ada. Riwayat penyakit diatur ke: %s\n", pasienToDiagnose->Username, pasienToDiagnose->RiwayatPenyakit);
    }
}