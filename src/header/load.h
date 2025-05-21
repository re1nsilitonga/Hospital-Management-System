#ifndef LOAD_H
#define LOAD_H

#include "boolean.h"
#include "listdin.h"
#include "set.h"
#include "user.h"
#include "map.h"
#include "denah.h"
#include "penyakit.h"
#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

boolean loadData(dataAkun *da, const char *folder, Map *map, Denah *hospital);
boolean loadHospitalData(Denah *hospital, const char *folder, dataAkun *da, Map *map);
boolean loadDataPenyakit(dataPenyakit *daPenyakit, const char *folder, Map *map);

#endif