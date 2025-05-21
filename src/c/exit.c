#include "exit.h"

void Exit(boolean IsLogin, dataAkun *da)
{
    printf(">>> EXIT\n");
    if (IsLogin)
    {
        char respon;
        int inputvalid = 0;
        while (!inputvalid)
        {
            printf("Apakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n): ");
            respon = getchar();
            while (getchar() != '\n')
                ;
            if (respon == 'y' || respon == 'Y')
            {
                inputvalid = 1;
            }
            else if (respon == 'n' || respon == 'N')
            {
                inputvalid = 1;
            }
            else
            {
                printf("Input tidak valid. Silakan masukkan ulang 'y' atau 'n'!\n");
            }
        }
        printf("Terima kasih telah menggunakan program ini. Sampai jumpa!\n");
    }
    else
    {
        printf("Keluar dari program...\n");
    }
    printf("Terima kasih telah menggunakan program ini. Sampai jumpa!\n");
    return;
}