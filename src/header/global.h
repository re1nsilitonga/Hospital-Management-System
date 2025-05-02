#ifndef GLOBAL_H
#define GLOBAL_H
#include <stdio.h>

#define boolean unsigned char
#define true 1
#define false 0

typedef struct {
    char Username[50]; /* username */
    char Password[50]; /* password */
    int Id;            /* id akun */
    char Role[10];     /* role akun */
} Akun;

extern boolean IsLogin;  /* status login akun */
extern Akun CurrentUser; /* akun pengguna saat ini */

#endif
