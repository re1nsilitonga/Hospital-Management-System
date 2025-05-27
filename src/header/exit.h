#ifndef EXIT_H
#define EXIT_H

#include <stdio.h>
#include <stdlib.h>
#include "auth.h"
#include "user.h"
#include "boolean.h"
#include "denah.h"
#include "save.h"
#include "dataperut.h"

void Exit(const char *sourceFolder, dataAkun akunData, Denah denah, DataPerutPasien DPP);

#endif