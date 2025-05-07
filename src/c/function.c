#include "function.h"

void stripNewline(char *input)
{
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n')
    {
        input[len - 1] = '\0';
    }
}

void flushInput()
{
    while (getchar() != '\n' && !feof(stdin))
        ;
}

void readData(FILE *file, char *dest, int maxLen)
{
    int i = 0;
    char c;
    while ((c = fgetc(file)) != EOF && c != ',' && c != '\n' &&
           i < maxLen - 1)
    {
        dest[i++] = c;
    }
    dest[i] = '\0';

    if (c != ',' && c != '\n' && c != EOF)
    {
        ungetc(c, file);
    }
}

void loadData(dataAkun *da)
{
    FILE *file = fopen("file/user.csv", "r");
    if (!file)
    {
        perror("Gagal membuka file");
        return;
    }

    char temp[100];
    fgets(temp, sizeof(temp), file); // skip header
    while (!feof(file))
    {
        if (da->jumlah == da->kapasitas)
        {
            da->kapasitas *= 2;
            da->data = realloc(da->data, da->kapasitas * sizeof(Akun));
            if (!da->data)
            {
                perror("Gagal realokasi memori");
                exit(1);
            }
        }

        Akun akun;
        char buffer[100];

        readData(file, buffer, sizeof(buffer));
        akun.Id = atoi(buffer);

        readData(file, akun.Username, sizeof(akun.Username));
        readData(file, akun.Password, sizeof(akun.Password));
        readData(file, akun.Role, sizeof(akun.Role));

        // abaikan sisa kolom sampai akhir baris
        int c;
        while ((c = fgetc(file)) != '\n' && c != EOF)
            ;

        da->data[da->jumlah++] = akun;
    }

    fclose(file);
}

void login(dataAkun *da, Akun *CurrentUser, boolean *isLogin)
{
    if (*isLogin)
    {
        printf("Tidak bisa login karena anda sudah login!\n");
        return;
    }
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

    // Loop through the list of accounts and check for a match
    for (int i = 0; i < da->jumlah; i++)
    {
        if (strcmp(da->data[i].Username, inputUsername) == 0)
        {
            usernameFound = true;
            if (strcmp(da->data[i].Password, inputPassword) == 0)
            {
                *isLogin = 1; // Mark the user as logged in
                *CurrentUser =
                    da->data[i]; // Set the current user to the matched account
                printf("Login berhasil! Halo, %s (%s)!\n",
                       CurrentUser->Username, CurrentUser->Role);
                return;
            }
            else
            {
                printf("Password salah untuk pengguna %s!\n",
                       da->data[i].Username);
                return;
            }
        }
    }

    if (!usernameFound)
    {
        printf("Username tidak ditemukan!\n");
    }
}

void logout(Akun *CurrentUser, boolean *isLogin)
{
    if (*isLogin == false)
    {
        printf("Anda belom login!\n");
        return;
    }
    memset(CurrentUser, 0, sizeof(Akun));

    *isLogin = false;

    printf("Logout berhasil! Sampai jumpa!\n");
}

void registerAccount(dataAkun *da, Akun akun) { insertLast(da, akun); }

char toLower(char c)
{
    if (c >= 'A' && c <= 'Z')
    {
        return c + ('a' - 'A');
    }
    return c;
}

void toLowerString(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        str[i] = toLower(str[i]);
    }
}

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

void help(Akun *akun, boolean *isLogin)
{
    if (!*isLogin)
    {
        printf("=========== HELP ===========\n\n");
        printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n\n");
        printf("LOGIN: Masuk ke dalam akun yang sudah terdaftar\n");
        printf("REGISTER: Membuat akun baru\n");
    }
    else
    {
        printf("=========== HELP ===========\n\n");
        if (strcmp(akun->Role, "Dokter") == 0)
        {
            printf("Halo Dokter %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", akun->Username);
            printf("LOGOUT: Keluar dari akun yang sedang digunakan\n");
            printf("DIAGNOSIS: Melakukan diagnosis penyakit pasien berdasarkan kondisi tubuh pasien\n");
        }
        else if (strcmp(akun->Role, "Manager") == 0)
        {
            printf("Halo Manager %s. Kenapa kamu memanggil command HELP? Kan kamu manager, tapi yasudahlah kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", akun->Username);
            printf("LOGOUT: Keluar dari akun yang sedang digunakan\n");
            printf("TAMBAH_DOKTER: Mendaftarkan dokter baru ke sistem\n");
        }
        else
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
