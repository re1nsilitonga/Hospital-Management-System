#ifndef SAVE_H
#define SAVE_H

#include "user.h" 
#include "dataperut.h"

void Save(const char *sourceFolder, const char *targetFolder, dataAkun da, Denah denah, DataPerutPasien DPP);
void SaveUser(const char *folderName, dataAkun akunData);
void SaveKonfig(const char *folderName, Denah denah, dataAkun akunData, DataPerutPasien DPP);
void CopyFile(const char *src, const char *dest);
void CopyStaticFiles(const char* sourceFolder, const char* targetFolder);

#endif 