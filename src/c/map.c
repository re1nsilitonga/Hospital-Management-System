#include "map.h"
#include <stdlib.h>

void createMap(Map *map) {
    for (int i = 0; i < MAP_CAPACITY; ++i) {
        map->data[i].occupied = false;
    }
}

void insertMap(Map *map, int key, Akun *value) {
    int index = key % MAP_CAPACITY;
    while (map->data[index].occupied && map->data[index].key != key) {
        index = (index + 1) % MAP_CAPACITY;
    }
    map->data[index].key = key;
    map->data[index].value = value;
    map->data[index].occupied = true;
}

Akun *mapGet(Map *map, int key) {
    int index = key % MAP_CAPACITY;
    int start = index;

    while (map->data[index].occupied) {
        if (map->data[index].key == key) {
            return map->data[index].value;
        }
        index = (index + 1) % MAP_CAPACITY;
        if (index == start) break;
    }
    return NULL;
}