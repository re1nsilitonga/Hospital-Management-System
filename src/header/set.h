#ifndef SET_H
#define SET_H

typedef struct {
    char **data;  // Array of strings
    int size;     // Jumlah elemen saat ini
    int capacity; // Kapasitas maksimum sebelum realloc
} Set;

void createSet(Set *s, int capacity);
void freeSet(Set *s);
int containsSet(Set *s, const char *value);
void insertSet(Set *s, const char *value);
void removeValueSet(Set *s, const char *value);

#endif
