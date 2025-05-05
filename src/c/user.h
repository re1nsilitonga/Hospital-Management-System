#ifndef USER_H
#define USER_H

typedef struct {
    char Username[50]; /* username */
    char Password[50]; /* password */
    int Id;            /* id akun */
    char Role[10];     /* role akun */
                       // Harus diisi detak, saturasi
} Akun;

typedef struct {
    Akun *data;
    int jumlah;
    int kapasitas;
} dataAkun; // basically listdinamis

#endif
