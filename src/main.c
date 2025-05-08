#include "auth.h"
#include "listdin.h"
#include "set.h"
#include "map.h"
#include "load.h"
#include "denah.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <nama_folder>\n", argv[0]);
        return 1;
    }

    const char *folder = argv[1];

    // Alokasi memori untuk tabel data akun
    dataAkun tabeldata;
    tabeldata.jumlah = 0;
    tabeldata.kapasitas = 10;
    tabeldata.data = malloc(tabeldata.kapasitas * sizeof(Akun));
    if (!tabeldata.data)
    {
        perror("Gagal alokasi memori");
        return 1;
    }

    // Inisialisasi map untuk pencarian akun berdasarkan ID
    Map akunMap;
    createMap(&akunMap);

    // Load data akun dan masukkan ke map
    if (!loadData(&tabeldata, folder, &akunMap))
    {
        free(tabeldata.data);
        return 1;
    }

    // Load data rumah sakit
    Denah hospital;
    if (!loadHospitalData(&hospital, folder, &tabeldata, &akunMap))
    {
        fprintf(stderr, "Gagal memuat data rumah sakit\n");
        free(tabeldata.data);
        return 1;
    }

    boolean isLogin = false;
    Akun akun;

    // Menu utama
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
        else if (strcmp(input, "LIHAT_DENAH") == 0) {
            LIHAT_DENAH(&hospital);
        }
        else if (strncmp(input, "LIHAT_RUANGAN", 13) == 0) {
            // Lewati "LIHAT_RUANGAN" dan spasi
            int i = 13;
            while (input[i] == ' ') i++; // skip spasi

            char kode[10];
            int j = 0;
            while (input[i] != '\0' && input[i] != '\n' && input[i] != ' ' && j < 9) {
                kode[j++] = input[i++];
            }
            kode[j] = '\0'; // null-terminate

            if (j > 0) {
                LIHAT_RUANGAN(&hospital, kode);
            } else {
                printf("Kode ruangan tidak ditemukan!\n");
            }
        }
        else
        {
            break;
        }
    }

    // Membersihkan memori
    free(tabeldata.data);
    for (int i = 0; i < hospital.panjang; ++i)
    {
        free(hospital.grid[i]);
    }
    free(hospital.grid);

    return 0;
}