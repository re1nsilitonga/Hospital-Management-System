#include "minum.h"

void InitPerut(dataAkun *da, DataPerutPasien *DPP){
    // Data Perut Pasien
    for (int i = 0; i < da->jumlah; i++) {
        if (strcmp(da->data[i].Role, "pasien") == 0) {
            CreateEmpty(&(DPP->data[DPP->jumlah].Perut));
            DPP->data[DPP->jumlah].IdPasien = da->data[i].Id;
            DPP->jumlah++;
        }
    }
}

void MinumObat(Akun *CurrentUser, boolean isLogin, DataPerutPasien *DaPerutPasien, dataAkun *da){
    // Jika pengguna belum login maka tidak bisa akses
    if (!(isLogin)) {
        printf("Silahkan log in terlebih dahulu untuk mengakses menu ini.\n");
        return;
    }
    // Jika pengguna sudah log in maka perlu validasi role
    if (strcmp(CurrentUser->Role, "pasien") != 0){ // Bukan manager
        printf("Menu ini hanya dapat diakses oleh pasien!\n");
        return;
    }

    // Jika pengguna adalah pasien
    if (CurrentUser->inventoryObat.jumlah == 0) {
        printf("Kamu tidak memiliki obat di inventory.\n");
        return;
    }

    printf("============ DAFTAR OBAT ============\n");
    for (int i = 0 ; i < CurrentUser->inventoryObat.jumlah; i++){
        printf("%d. %s\n", i+1, CurrentUser->inventoryObat.data[i].nama);
    }
    printf(">>> Pilih obat untuk diminum: ");
    int pilihan;
    scanf("%d", &pilihan);
    flushInput();
    pilihan = pilihan - 1;

    // Jika pilihan tidak valid
    if(pilihan < 0 || pilihan >= CurrentUser->inventoryObat.jumlah){
        printf("Pilihan tidak valid.\n");
        return;
    }

    // Pilihan valid
    InitPerut(da, DaPerutPasien);
    Obat obatDipilih = CurrentUser->inventoryObat.data[pilihan];
    boolean found = false;
    for (int i = 0; i < DaPerutPasien->jumlah; i++) {
        if (DaPerutPasien->data[i].IdPasien == CurrentUser->Id) {
            Push(&(DaPerutPasien->data[i].Perut), obatDipilih);
            found = true;
            break;
        }
    }

    if (!found) {
        printf("Data perut pasien tidak ditemukan.\n");
        return;
    }

    // Hapus obat dari inventory
    DeleteObatAt(&(CurrentUser->inventoryObat), pilihan);

    printf("GLEKGLEKGLEK... %s berhasil diminum!\n", obatDipilih.nama);
}

void Penawar(Akun *CurrentUser, boolean isLogin, DataPerutPasien *DaPerutPasien, dataAkun *da){
    // Jika pengguna belum login maka tidak bisa akses
    if (!(isLogin)) {
        printf("Silahkan log in terlebih dahulu untuk mengakses menu ini.\n");
        return;
    }
    // Jika pengguna sudah log in maka perlu validasi role
    if (strcmp(CurrentUser->Role, "pasien") != 0){ // Bukan manager
        printf("Menu ini hanya dapat diakses oleh pasien!\n");
        return;
    }

    // Jika pengguna adalah pasien
    InitPerut(da, DaPerutPasien);
    Obat ObatBuang;
    boolean found = false;
    for (int i = 0; i < DaPerutPasien->jumlah; i++) {
        if (DaPerutPasien->data[i].IdPasien == CurrentUser->Id) {
            if(IsEmpty(DaPerutPasien->data[i].Perut)){
                printf("Perut kosong belum ada obat yang dimakan.\n");
                return;
            }
            Pop(&(DaPerutPasien->data[i].Perut), &ObatBuang);
            insertLastObat(&(CurrentUser->inventoryObat), ObatBuang);
            found = true;
            break;
        }
    }
    if (!found) {
        printf("Data perut pasien tidak ditemukan.\n");
        return;
    }
    printf("UWEKKK... %s keluar dan kembali ke inventory!\n", ObatBuang.nama);
}