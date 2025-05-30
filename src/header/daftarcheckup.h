#ifndef DAFTARCHECKUP_H
#define DAFTARCHECKUP_H

#include "boolean.h"
#include "user.h"
#include "linkedlist.h"
#include "map.h"
#include "listdin.h"
#include "denah.h"

#define MAX_ANTRIAN 100

typedef struct
{
    MapLinkedListQueue doctorQueues;
} DoctorQueueMap;

extern dataAkun tabelAkun;
extern Akun *findDoctorById(int idDokter, dataAkun *da);
extern boolean isPatientAlreadyInQueue(Akun *pasien, DoctorQueueMap *dqm);
void createDoctorQueueMap(DoctorQueueMap *dqm);
void checkUpRegistration(Akun *pasien, DoctorQueueMap *dqm, Denah *hospital);
void displayPatientQueue(Akun *pasien, DoctorQueueMap *dqm);
void freeDoctorQueueMap(DoctorQueueMap *dqm);

#endif