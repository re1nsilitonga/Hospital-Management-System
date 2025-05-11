#include "tambahdokter.h"

// Prosedur menambahkan account ke akhir array
void registerAccount(dataAkun *da, Akun akun) { insertLast(da, akun); }

// Fungsi mengubah char kapital menjadi char kecil
char toLower(char c)
{
    // Berdasarkan ASCII
    if (c >= 'A' && c <= 'Z') // Jika ada kapital
    {
        return c + ('a' - 'A');
    }
    return c;
}

// Prosedur mengubah string yang mengandung char kapital menjadi char kecil
void toLowerString(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        str[i] = toLower(str[i]);
    }
}

// Fungsi cek apakah suatu string mengandung angka
int containsNumber(const char *str) {
    for (int i = 0; str[i] != '\0'; ++i){
        if (str[i] >= '0' && str[i] <= '9') return 1; // Jika ada angka
    }
    return 0; // Jika tidak ada angka
}

// Prosedur penambahan akun dokter (hanya bisa diakses manager)
void TambahDokter(dataAkun *da, Akun *CurrentUser, boolean isLogin)
{
    // Jika pengguna belum login maka tidak bisa akses
    if (!(isLogin)) {
        printf("Silahkan log in terlebih dahulu untuk mengakses menu ini.\n");
        return;
    }
    // Jika pengguna sudah log in maka perlu validasi role
    if (strcmp(CurrentUser->Role, "manager") != 0){ // Bukan manager
        printf("Menu ini hanya dapat diakses oleh manager!\n");
        return;
    }
    // Jika manager maka membaca input pengguna
    char username[100], password[100];
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);
    flushInput();

    // Inisialisasi set
    Set st;
    createSet(&st, 100);
    // Username dari array load dataAkun di copy ke dalam set 
    for (int i = 0; i < da->jumlah; i++)
    {
        char lower[100];
        strcpy(lower, da->data[i].Username);
        toLowerString(lower); // Case insensitive (menjadi huruf kecil semua)
        insertSet(&st, lower); // Ditambahkan ke set apabila username bersifat unik sehingga tidak ada yang sama
    }

    // Apabila mengandung angka maka tidak bisa register
    if (containsNumber(username)){
        printf("Username tidak boleh mengandung angka! Silahkan coba yang lain.\n");
        freeSet(&st);
        return;
    }

    char usernameLower[100];
    strcpy(usernameLower, username);
    toLowerString(usernameLower); // Input pengguna diubah menjadi huruf kecil semua

    // Validasi apabila di dalam set sudah ada username yang sama dengan input pengguna
    if (containsSet(&st, usernameLower)) // Jika ada yang sama
    {
        printf("Registrasi gagal! Username %s sudah digunakan. Silakan coba yang lain.\n", username);
        freeSet(&st);
        return;
    }

    // Jika belum ada tambahkan ke array dataAkun
    Akun akunBaru;
    akunBaru.Id = da->jumlah + 1;
    strcpy(akunBaru.Username, username);
    strcpy(akunBaru.Password, password);
    strcpy(akunBaru.Role, "dokter");
    registerAccount(da, akunBaru);
    printf("Registrasi berhasil! Dokter %s telah ditambahkan.\n", username);
    freeSet(&st);
}

// Prosedur assign dokter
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

