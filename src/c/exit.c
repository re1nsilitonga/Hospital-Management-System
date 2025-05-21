#include "exit.h"
#include <stdio.h>
#include <stdlib.h>
#include "auth.h"

void Exit(const char *folder, dataAkun tabeldata) {
    char respon;
    int inputValid = 0;
    while (!inputValid) {
        printf("Apakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n): ");
        respon = getchar();
        while (getchar() != '\n');
        if (respon == 'y' || respon == 'Y') {
            Save(folder, tabeldata);
            inputValid = 1;
        } 
        else if (respon == 'n' || respon == 'N') {
            inputValid = 1;
        }
        else {
            printf("Input tidak valid. Silakan masukkan ulang 'y' atau 'n'!\n");
        }
    }
    printf("Terima kasih telah menggunakan program ini. Sampai jumpa!\n");
    return;
}