#include "pulangdok.h"
#include "diagnosis.h"

void PulangDok(Akun *CurrentUser, boolean isLogin, Denah *hospital, DataPerutPasien *DaPerutPasien, dataObatPenyakit *relasiObatPenyakit, dataAkun *da, DoctorQueueMap *doctorQueues) {
    if (!isLogin) {
        printf("Silakan log in terlebih dahulu untuk mengakses menu ini.\n");
        return;
    }

    if (strcmp(CurrentUser->Role, "pasien") != 0) {
        printf("Menu ini hanya dapat diakses oleh pasien!\n");
        return;
    }

    if (strcmp(CurrentUser->RiwayatPenyakit, "") == 0 || strcmp(CurrentUser->RiwayatPenyakit, "Tidak ada diagnosis yang cocok") == 0) {
        printf("Kamu belum menerima diagnosis apapun dari dokter, jangan buru-buru pulang!\n");
        return;
    }

    if (CurrentUser->inventoryObat.jumlah > 0) {
        printf("Masih ada obat yang belum kamu habiskan, minum semuanya dulu yukk!\n");
        return;
    }

    // Ambil urutan obat yang seharusnya diminum dari relasiObatPenyakit
    Obat expected[100];
    int jumlahExpected = 0;

    for (int k = 0; k < relasiObatPenyakit->jumlah; k++) {
        if (strcmp(relasiObatPenyakit->data[k].penyakit.NamaPenyakit, CurrentUser->RiwayatPenyakit) == 0) {
            int pos = relasiObatPenyakit->data[k].urutan_minum - 1;
            expected[pos] = relasiObatPenyakit->data[k].obat;
            if (jumlahExpected < relasiObatPenyakit->data[k].urutan_minum) {
                jumlahExpected = relasiObatPenyakit->data[k].urutan_minum;
            }
        }
    }

    // Ambil stack perut dari DataPerutPasien
    Stack *perut = NULL;
    for (int p = 0; p < DaPerutPasien->jumlah; p++) {
        if (DaPerutPasien->data[p].IdPasien == CurrentUser->Id) {
            perut = &(DaPerutPasien->data[p].Perut);
            break;
        }
    }

    if (perut == NULL) {
        printf("Data perut pasien tidak ditemukan.\n");
        return;
    }

    if (Top(*perut) + 1 != jumlahExpected) {
        goto urutan_salah;
    }

    for (int i = 0; i < jumlahExpected; i++) {
        if (strcmp(perut->data[i].nama, expected[i].nama) != 0) {
            goto urutan_salah;
        }
    }

    // Pasien boleh pulang
    printf("Selamat! Kamu sudah dinyatakan sembuh oleh dokter. Silahkan pulang dan semoga sehat selalu!\n");

    // Reset akun pasien
    copyString(CurrentUser->RiwayatPenyakit, "");
    CurrentUser->SuhuTubuh = -1;
    CurrentUser->TekananDarahSistolik = -1;
    CurrentUser->TekananDarahDiastolik = -1;
    CurrentUser->DetakJantung = -1;
    CurrentUser->SaturasiOksigen = -1;
    CurrentUser->KadarGulaDarah = -1;
    CurrentUser->BeratBadan = -1;
    CurrentUser->TinggiBadan = -1;
    CurrentUser->KadarKolesterol = -1;
    CurrentUser->Trombosit = -1;
    CurrentUser->inventoryObat.jumlah = 0;

    for (int i = 0; i < hospital->panjang; i++) {
        for (int j = 0; j < hospital->lebar; j++) {
            Ruangan *ruang = &hospital->grid[i][j];
            if (ruang->dokter != NULL && ruang->dokter->Id == CurrentUser->Id) {
                for (int k = 0; k < ruang->jumlahPasien; k++) {
                    if (ruang->pasien[k].Id == CurrentUser->Id) {
                        for (int l = k; l < ruang->jumlahPasien - 1; l++) {
                            ruang->pasien[l] = ruang->pasien[l + 1];
                        }
                        ruang->jumlahPasien--;
                        break;
                    }
                }
                if (ruang->antrian.length > 0) {
                    Akun *nextPasien = ruang->antrian.pasien[0];
                    // Geser antrian ke kiri
                    for (int m = 0; m < ruang->antrian.length - 1; m++) {
                        ruang->antrian.pasien[m] = ruang->antrian.pasien[m + 1];
                    }
                    ruang->antrian.length--;
                    ruang->pasien[ruang->jumlahPasien++] = *nextPasien;
                }
                // Dequeue dari antrian diagnosis dokter
                LinkedListQueue *doctorQueue = mapGetLinkedListQueue(&(doctorQueues->doctorQueues), ruang->dokter->Id);
                if (doctorQueue != NULL) {
                    dequeueLinkedListQueue(doctorQueue);
                }
                break;
            }
        }
    }

    return;

urutan_salah:
    printf("Dokter sedang memeriksa keadaanmu...\n");
    printf("Maaf, tapi kamu masih belum bisa pulang!\n");

    printf("Urutan peminuman obat yang diharapkan:\n");
    for (int i = 0; i < jumlahExpected; i++) {
        printf("%s", expected[i].nama);
        if (i != jumlahExpected - 1) printf(" -> ");
    }

    printf("\nUrutan obat yang kamu minum:\n");
    for (int i = 0; i <= Top(*perut); i++) {
        printf("%s", perut->data[i].nama);
        if (i != Top(*perut)) printf(" -> ");
    }

    printf("\nSilahkan kunjungi dokter untuk meminta penawar yang sesuai!\n");
    return;
}