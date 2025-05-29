#ifndef DIAGNOSIS_H
#define DIAGNOSIS_H

#include "user.h"
#include "map.h"
#include "denah.h"
#include "linkedlist.h"
#include "boolean.h"
#include "daftarcheckup.h"
#include "penyakit.h"

int stringEquals(const char *a, const char *b);
void copyString(char *dest, const char *src);
boolean isDiagnosis(Akun *pasien);
void diagnosis(dataAkun *da, dataPenyakit *dp, MapAkun *akunMap, Akun *CurrentUser, Denah *hospital, DoctorQueueMap *doctorQueues);

#endif