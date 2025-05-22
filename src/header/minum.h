#include "auth.h"
#include "stack.h"
#include "user.h"

typedef struct{
    int IdPasien; // ID pasien
    Stack Perut; // Perut pasien bersangkutan
} PerutPasien;

typedef struct{
    PerutPasien *data; // Array of PerutPasien
    int jumlah; // Jumlah data
    int kapasitas; // Kapasitas array
} DataPerutPasien;

void MinumObat(Akun *CurrentUser, boolean isLogin, DataPerutPasien *DaPerutPasien);
