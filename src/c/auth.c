#include "auth.h"

// Mengubah char terakhir dari suatu baris yang adalah '\n' menjadi '\0'
void stripNewline(char *input)
{
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n')
    {
        input[len - 1] = '\0';
    }
}

// Mengabaikan char '\n'
void flushInput()
{
    while (getchar() != '\n' && !feof(stdin))
        ;
}

// Prosedur melakukan login
void login(dataAkun *da, Akun *CurrentUser, boolean *isLogin)
{
    // Pengecekan variabel isLogin sebagai indikator login pengguna
    if (*isLogin)
    {
        printf("Tidak bisa login karena anda sudah login!\n");
        return;
    }
    // Menerima input pengguna berupa string dari username dan password
    char inputUsername[50], inputPassword[50];
    boolean usernameFound = false;

    printf("=== Login ===\n");
    printf("Username: ");
    scanf("%s", inputUsername);
    stripNewline(inputUsername);
    printf("Password: ");
    scanf("%s", inputPassword);
    while (getchar() != '\n' && !feof(stdin))
        ;

    // Menelusuri secara traversal array da.data
    for (int i = 0; i < da->jumlah; i++)
    {
        // validasi input username terhadap username terdaftar
        if (strcmp(da->data[i].Username, inputUsername) == 0) // Username sesuai
        {
            usernameFound = true;
            // Username sesuai maka lanjut validasi password
            if (strcmp(da->data[i].Password, inputPassword) == 0) // Password sesuai
            {
                *isLogin = 1;
                *CurrentUser =
                    da->data[i];
                printf("Login berhasil! Halo, %s (%s)!\n",
                       CurrentUser->Username, CurrentUser->Role);
                return;
            }
            else // Password tidak sesuai
            {
                printf("Password salah untuk pengguna %s!\n",
                       da->data[i].Username);
                return;
            }
        }
    }

    if (!usernameFound) // Username tidak sesuai
    {
        printf("Username tidak ditemukan!\n");
    }
}

// Prosedur log out
void logout(Akun *CurrentUser, boolean *isLogin)
{
    // Validasi apakah pengguna sudah log in
    if (*isLogin == false) // Pengguna belum log in
    {
        printf("Anda belom login!\n");
        return;
    }
    // Pengguna sudah log in
    memset(CurrentUser, 0, sizeof(Akun));

    *isLogin = false;

    printf("Logout berhasil! Sampai jumpa!\n");
}

// Prosedur menambahkan account ke ahir array
void registerAccount(dataAkun *da, Akun akun) { insertLast(da, akun); }

// Fungsi mengubah char kapital menjadi char kecil
char toLower(char c)
{
    if (c >= 'A' && c <= 'Z')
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

// OTW DIUBAH
void regist(dataAkun *da)
{
    char username[100], password[100];
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);
    flushInput();

    Set st;
    createSet(&st, 100);

    for (int i = 0; i < da->jumlah; i++)
    {
        char lower[100];
        strcpy(lower, da->data[i].Username);
        toLowerString(lower);
        insertSet(&st, lower);
    }

    char usernameLower[100];
    strcpy(usernameLower, username);
    toLowerString(usernameLower);

    if (containsSet(&st, usernameLower))
    {
        printf("Username sudah digunakan. Silakan coba yang lain.\n");
        return;
    }
    Akun akunBaru;
    akunBaru.Id = da->jumlah + 1;
    strcpy(akunBaru.Username, username);
    strcpy(akunBaru.Password, password);
    strcpy(akunBaru.Role, "pasien");

    registerAccount(da, akunBaru);
    printf("Registrasi berhasil!\n");
}

// Prosedur menampilkan daftar command yang dapat diakses pengguna berdasarkan role
void help(Akun *akun, boolean *isLogin)
{
    // Validasi isLogin
    if (!*isLogin) // Belum login
    {
        printf("=========== HELP ===========\n\n");
        printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n\n");
        printf("LOGIN: Masuk ke dalam akun yang sudah terdaftar\n");
        printf("REGISTER: Membuat akun baru\n");
    }
    else // Sudah login
    {
        printf("=========== HELP ===========\n\n");
        // Validasi role
        if (strcmp(akun->Role, "dokter") == 0) // Role dokter
        {
            printf("Halo Dokter %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", akun->Username);
            printf("LOGOUT: Keluar dari akun yang sedang digunakan\n");
            printf("DIAGNOSIS: Melakukan diagnosis penyakit pasien berdasarkan kondisi tubuh pasien\n");
        }
        else if (strcmp(akun->Role, "manager") == 0) // Role manager
        {
            printf("Halo Manager %s. Kenapa kamu memanggil command HELP? Kan kamu manager, tapi yasudahlah kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", akun->Username);
            printf("LOGOUT: Keluar dari akun yang sedang digunakan\n");
            printf("TAMBAH_DOKTER: Mendaftarkan dokter baru ke sistem\n");
        }
        else // Role pasien
        {
            printf("Selamat datang, %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", akun->Username);
            printf("LOGOUT: Keluar dari akun yang sedang digunakan\n");
            printf("DAFTAR_CHECKUP: Mendaftarkan diri untuk pemeriksaan dokter\n");
        }
    }
    printf("\nFootnote:\n");
    printf("Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar\n");
    printf("Jangan lupa untuk memasukkan input yang valid\n");
}

void forgotPassword(dataAkun *da);
