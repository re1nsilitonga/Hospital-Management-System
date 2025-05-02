#include "login.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

boolean IsLogin = false;
Akun CurrentUser;

void bacaData(FILE *file, char *dest, int maxLen) {
    int i = 0;
    char c;
    while ((c = fgetc(file)) != ',' && c != EOF && i < maxLen - 1) {
        dest[i++] = c;
    }
    dest[i] = '\0';
}

void Login() {
    FILE *file =
        fopen("src/file/user.csv", "r"); /* buka file user.csv untuk dibaca */
    if (file == NULL) {
        printf("Error: File user.csv tidak bisa dibuka.\n");
        return;
    }

    char inputUsername[50], inputPassword[50], c;

    while ((c = fgetc(file)) != '\n' && c != EOF)
        ; /* skip header dari csv */

    printf("=== Login ===\n");
    printf("Username: ");
    scanf("%s", inputUsername);
    printf("Password: ");
    scanf("%s", inputPassword);

    while (1) {
        Akun temp;
        char idStr[10];

        bacaData(file, idStr, 10);
        if (feof(file))
            break;
        bacaData(file, temp.Username, 50);
        bacaData(file, temp.Password, 50);
        bacaData(file, temp.Role, 10);

        temp.Id = atoi(idStr);

        while ((c = fgetc(file)) != '\n' && c != EOF)
            ; /* skip karakter yang tersisa pada line ini */

        if (strcmp(temp.Username, inputUsername) == 0 &&
            strcmp(temp.Password, inputPassword) == 0) {
            IsLogin = true;
            CurrentUser = temp;
            if (strcmp(CurrentUser.Role, "manager") == 0) {
                printf("Login berhasil! Halo, Manager %s!\n",
                       CurrentUser.Username);
            } else if (strcmp(CurrentUser.Role, "dokter") == 0) {
                printf("Login berhasil! Halo, Dokter %s!\n",
                       CurrentUser.Username);
            } else if (strcmp(CurrentUser.Role, "pasien") == 0) {
                printf("Login berhasil! Halo, %s! Ada keluhan apa?\n",
                       CurrentUser.Username);
            }
            fclose(file);
            return;
        } else if (strcmp(temp.Username, inputUsername) == 0 &&
                   strcmp(temp.Password, inputPassword) != 0) {
            printf("Password salah untuk pengguna yang bernama %s!\n",
                   temp.Username);
            fclose(file);
            return;
        }
    }
    printf("Tidak ada Manager, Dokter, ataupun Pasien yang bernama %s!\n",
           inputUsername);
    return;
}
