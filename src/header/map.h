#ifndef MAP_H
#define MAP_H

#include "user.h"
#include "boolean.h"
#include "penyakit.h"
#include "obat.h"
#include <string.h>

#define MAP_CAPACITY 100007
#define MAP_LOAD_FACTOR 0.7

typedef struct
{
    int key;
    Akun *value;
    boolean occupied;
} MapEntryAkun;

typedef struct
{
    int key;
    Penyakit *value;
    boolean occupied;
} MapEntryPenyakit;

typedef struct
{
    int key;
    Obat *value;
    boolean occupied;
} MapEntryObat;

typedef struct
{
    int key;
    ObatPenyakit *value;
    boolean occupied;
} MapEntryObatPenyakit;

typedef struct
{
    MapEntryAkun *data;
    int capacity;
    int size;
} MapAkun;

typedef struct
{
    MapEntryPenyakit *data;
    int capacity;
    int size;
} MapPenyakit;

typedef struct
{
    MapEntryObat *data;
    int capacity;
    int size;
} MapObat;

typedef struct
{
    MapEntryObatPenyakit *data;
    int capacity;
    int size;
} MapObatPenyakit;

void createMapAkun(MapAkun *map);
void createMapPenyakit(MapPenyakit *map);
void createMapObat(MapObat *map);
void createMapObatPenyakit(MapObatPenyakit *map);

void insertMapAkun(MapAkun *map, int key, Akun *value);
void insertMapPenyakit(MapPenyakit *map, int key, Penyakit *value);
void insertMapObat(MapObat *map, int key, Obat *value);
void insertMapObatPenyakit(MapObatPenyakit *map, int key, ObatPenyakit *value);

Akun *mapGetAkun(MapAkun *map, int key);
Penyakit *mapGetPenyakit(MapPenyakit *map, int key);
Obat *mapGetObat(MapObat *map, int key);
ObatPenyakit *mapGetObatPenyakit(MapObatPenyakit *map, int key);

void freeMapAkun(MapAkun *map);
void freeMapPenyakit(MapPenyakit *map);
void freeMapObat(MapObat *map);
void freeMapObatPenyakit(MapObatPenyakit *map);

#endif