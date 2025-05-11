#include "tambahdokter.h"

void AssignDokter(Hospital *hospital, dataAkun *dAkun, Akun *CurrentUser, boolean isLogin) {
    if (!isLogin) {
        printf("Silakan login terlebih dahulu untuk mengakses menu ini.\n");
        return;
    }

    if (strcmp(CurrentUser->Role, "manager") != 0) {
        printf("Menu ini hanya dapat diakses oleh manager!\n");
        return;
    }

    char username[100], ruangan[100];
    printf("Username: ");
    scanf("%s", username);
    printf("Ruangan: ");
    scanf("%s", ruangan);
    flushInput();

    // Validasi bahwa username adalah dokter
    boolean isDokterValid = false;
    for (int i = 0; i < dAkun->jumlah; i++) {
        if (strcmp(dAkun->data[i].Username, username) == 0 &&
            strcmp(dAkun->data[i].Role, "dokter") == 0) {
            isDokterValid = true;
            break;
        }
    }
    if (!isDokterValid) {
        printf("Username %s tidak ditemukan atau bukan dokter!\n", username);
        return;
    }

    // Konversi ruangan A1 -> indeks
    int baris = ruangan[0] - 'A';
    int kolom = atoi(&ruangan[1]) - 1;

    if (baris < 0 || baris >= hospital->rows || kolom < 0 || kolom >= hospital->cols) {
        printf("Ruangan %s tidak valid!\n", ruangan);
        return;
    }

    // Cek apakah dokter sudah diassign ke ruangan lain
    char ruanganAsal[10];
    boolean dokterSudahDiassign = false;
    for (int i = 0; i < hospital->rows; i++) {
        for (int j = 0; j < hospital->cols; j++) {
            if (strcmp(hospital->grid[i][j].dokter, username) == 0) {
                sprintf(ruanganAsal, "%c%d", 'A' + i, j + 1);
                dokterSudahDiassign = true;
                break;
            }
        }
        if (dokterSudahDiassign) break;
    }

    // Cek apakah ruangan sudah diisi dokter lain
    boolean ruanganSudahTerisi = strlen(hospital->grid[baris][kolom].dokter) > 0;
    char *dokterLama = hospital->grid[baris][kolom].dokter;

    if (dokterSudahDiassign && ruanganSudahTerisi) {
        printf("Dokter %s sudah menempati ruangan %s!\n", username, ruanganAsal);
        printf("Ruangan %s juga sudah ditempati dokter %s!\n", ruangan, dokterLama);
    } else if (dokterSudahDiassign) {
        printf("Dokter %s sudah diassign ke ruangan %s!\n", username, ruanganAsal);
    } else if (ruanganSudahTerisi) {
        printf("Dokter %s sudah menempati ruangan %s!\n", dokterLama, ruangan);
        printf("Silakan cari ruangan lain untuk dokter %s.\n", username);
    } else {
        // Assign dokter ke ruangan
        strcpy(hospital->grid[baris][kolom].dokter, username);
        printf("Dokter %s berhasil diassign ke ruangan %s!\n", username, ruangan);
    }
}
