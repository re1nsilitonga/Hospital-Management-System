#include "function.h"
#include "listdin.h"
#include "set.h"

int main()
{
    boolean isLogin = false;
    Akun akun;
    dataAkun tabeldata;
    createTable(&tabeldata, 100);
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
        else if (strcmp(input, "LOAD") == 0)
        {
            loadData(&tabeldata);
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
        else
        {
            break;
        }
    }
    return 0;
}
