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
#include "obat.h"
#include "dataperut.h"
#include "daftarcheckup.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

boolean loadData(
    dataAkun *da,
    const char *folder,
    MapAkun *mapAkun,
    Denah *hospital,
    dataPenyakit *daPenyakit,
    MapPenyakit *mapPenyakit,
    dataObat *daObat,
    MapObat *mapObat,
    dataObatPenyakit *daObatPenyakit,
    MapObatPenyakit *mapObatPenyakit,
    DataPerutPasien *dataPerutPasien,
    DoctorQueueMap *doctorQueues);

boolean loadHospitalData(Denah *hospital, const char *folder, dataAkun *da, MapAkun *map, dataObat *data_obat, MapObat *map_obat, DataPerutPasien *dataPerut, DoctorQueueMap *doctorQueues);
boolean loadDataPenyakit(dataPenyakit *daPenyakit, const char *folder, MapPenyakit *mapPenyakit);
boolean loadDataObat(dataObat *daObat, const char *folder, MapObat *mapObat);
boolean loadDataObatPenyakit(dataObatPenyakit *daObatPenyakit, const char *folder, MapObatPenyakit *mapObatPenyakit);

#endif