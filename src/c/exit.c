#include "exit.h"
#include <stdio.h>
#include <stdlib.h>

extern boolean IsLogin;
extern Akun CurrentUser;

void Exit() {
    if (IsLogin) {
        char respon;
        int inputvalid = 0;
        while (!inputvalid) {
            printf("Apakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n): ");
            respon = getchar();
            while (getchar() != '\n');
            if (respon == 'y' || respon == 'Y') {
                FILE *file = fopen("file/user.csv", "a");
                if (file) {
                    fprintf(file, "%d;%s;%s;%s\n",
                           CurrentUser.Id,
                           CurrentUser.Username,
                           CurrentUser.Password,
                           CurrentUser.Role);
                    fclose(file);
                    printf("Data berhasil disimpan!\n");
                } else {
                    printf("Gagal menyimpan!\n");
                }
                inputvalid=1;
            } 
            else if (respon == 'n' || respon == 'N') {
                inputvalid=1;
            }
            else {
                printf("Input tidak valid. Silakan masukkan ulang 'y' atau 'n'!\n");
            }
        }
        printf("Terima kasih telah menggunakan program ini. Sampai jumpa, %s!\n", CurrentUser.Username);
    } else {
        printf("Keluar dari program...\n");
    }
    exit(0);
}