#ifndef MAP_H
#define MAP_H

#include "user.h"
#include "boolean.h"
#include <string.h>

#define MAP_CAPACITY 100007
#define MAP_LOAD_FACTOR 0.7

typedef struct
{
    int key;
    Akun *value;
    boolean occupied;
} MapEntry;

typedef struct
{
    MapEntry *data;
    int capacity;
    int size;
} Map;

void createMap(Map *map);
void insertMap(Map *map, int key, Akun *value);
Akun *mapGet(Map *map, int key);
void freeMap(Map *map);

#endif