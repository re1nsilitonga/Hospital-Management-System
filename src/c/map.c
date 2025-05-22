#include "map.h"
#include <stdlib.h>
#include <stdio.h>

// Resize map
void _mapResize(Map *map)
{
    int new_capacity = map->capacity * 2;

    // Cari bilangan prima terdekat
    while (1)
    {
        boolean is_prime = true;
        for (int i = 2; i * i <= new_capacity; i++)
        {
            if (new_capacity % i == 0)
            {
                is_prime = false;
                break;
            }
        }
        if (is_prime)
            break;
        new_capacity++;
    }

    MapEntry *new_data = calloc(new_capacity, sizeof(MapEntry));

    // Rehash semua elemen
    for (int i = 0; i < map->capacity; i++)
    {
        if (map->data[i].occupied)
        {
            int new_idx = map->data[i].key % new_capacity;

            // Linear probing untuk array baru
            while (new_data[new_idx].occupied)
            {
                new_idx = (new_idx + 1) % new_capacity;
            }

            new_data[new_idx] = map->data[i];
        }
    }

    free(map->data);
    map->data = new_data;
    map->capacity = new_capacity;
}

void createMap(Map *map)
{
    map->data = calloc(MAP_CAPACITY, sizeof(MapEntry));
    map->capacity = MAP_CAPACITY;
    map->size = 0;
}

void insertMap(Map *map, int key, Akun *value)
{
    // Resize jika load factor melebihi threshold
    if ((float)map->size / map->capacity > MAP_LOAD_FACTOR)
    {
        _mapResize(map);
    }

    int idx = key % map->capacity;
    int start_idx = idx;

    // Linear probing
    while (map->data[idx].occupied && map->data[idx].key != key)
    {
        idx = (idx + 1) % map->capacity;
        if (idx == start_idx)
        { // Full cycle (harusnya tidak terjadi karena ada resize)
            fprintf(stderr, "Map penuh! Gagal insert key %d\n", key);
            return;
        }
    }

    if (!map->data[idx].occupied)
        map->size++;
    map->data[idx] = (MapEntry){key, value, true};
}

Akun *mapGet(Map *map, int key)
{
    int idx = key % map->capacity;
    int start_idx = idx;

    while (map->data[idx].occupied)
    {
        if (map->data[idx].key == key)
        {
            return map->data[idx].value;
        }
        idx = (idx + 1) % map->capacity;
        if (idx == start_idx)
            break; // Sudah mengecek semua slot
    }

    return NULL;
}

void freeMap(Map *map)
{
    free(map->data);
    map->data = NULL;
    map->capacity = 0;
    map->size = 0;
}