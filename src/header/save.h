#ifndef SAVE_H
#define SAVE_H

#include "user.h" 

void Save(const char *folder, dataAkun da, Denah denah);
void SaveUser(const char *folderName, dataAkun akunData);
void SaveKonfig(const char *folderName, Denah denah, dataAkun akunData);

#endif 