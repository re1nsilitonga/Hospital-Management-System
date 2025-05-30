#ifndef PULANGDOK_H
#define PULANGDOK_H

#include <stdio.h>
#include <string.h>
#include "boolean.h"
#include "user.h"
#include "obat.h"
#include "stack.h"
#include "map.h"
#include "queue.h"
#include "minum.h" 
#include "denah.h"
#include "daftarcheckup.h"


void PulangDok(Akun *CurrentUser, boolean isLogin, Denah *hospital, DataPerutPasien *DaPerutPasien, dataObatPenyakit *relasiObatPenyakit, dataAkun *da, DoctorQueueMap *doctorQueues);

#endif