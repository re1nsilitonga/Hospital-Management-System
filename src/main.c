#include "auth.h"
#include "listdin.h"
#include "set.h"
#include "load.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <nama_folder>\n", argv[0]);
        return 1;
    }

    const char *folder = argv[1];

    dataAkun tabeldata;
    tabeldata.jumlah = 0;
    tabeldata.kapasitas = 10;
    tabeldata.data = malloc(tabeldata.kapasitas * sizeof(Akun));
    if (!tabeldata.data)
    {
        perror("Gagal alokasi memori");
        return 1;
    }

    if (!loadData(&tabeldata, folder))
    {
        free(tabeldata.data);
        return 1;
    }

    boolean isLogin = false;
    Akun akun;

    for (;;)
    {
        char input[100];
        printf(">>> ");
        fgets(input, sizeof(input), stdin);
        stripNewline(input);
        if (strcmp(input, "LOGIN") == 0)
        {
            login(&tabeldata, &akun, &isLogin);
        }
        else if (strcmp(input, "LOGOUT") == 0)
        {
            logout(&akun, &isLogin);
        }
        else if (strcmp(input, "REGISTER") == 0)
        {
            regist(&tabeldata);
        }
        else if (strcmp(input, "HELP") == 0)
        {
            help(&akun, &isLogin);
        }
        else if (strcmp(input, "LUPA_PASSWORD") == 0)
        {
            forgotPassword(&tabeldata, &akun, &isLogin);
        }
        else
        {
            break;
        }
    }

    free(tabeldata.data);
    return 0;
}