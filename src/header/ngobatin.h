#ifndef NGOBATIN_H
#define NGOBATIN_H

#include "boolean.h"
#include "map.h"
#include "user.h"
#include "obat.h"
#include "daftarcheckup.h"
#include "diagnosis.h"

void ngobatin(Akun *CurrentUser, DoctorQueueMap *doctorQueues, MapObatPenyakit *mapObatPenyakit, MapObat *mapObat, dataPenyakit *dataPenyakit, Denah *hospital);

#endif
