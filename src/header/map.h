#ifndef MAP_H
#define MAP_H

#include "user.h"
#include <stdbool.h>

#define MAP_CAPACITY 1000

typedef struct {
    int key;
    Akun *value;
    bool occupied;
} MapEntry;

typedef struct {
    MapEntry data[MAP_CAPACITY];
} Map;

void createMap(Map *map);
void insertMap(Map *map, int key, Akun *value);
Akun *mapGet(Map *map, int key);

#endif