#include "pasien.h"
#include "daftarcheckup.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

extern dataAkun tabelAkun;

extern int stringEquals(const char *a, const char *b);
extern void copyString(char *dest, const char *src);
extern float parse_float(char *s);
extern int parse_int(char *s);

Akun *findDoctorById(int idDokter, dataAkun *da)
{
    int i;
    for (i = 0; i < da->jumlah; i++)
    {
        if (stringEquals(da->data[i].Role, "dokter") && da->data[i].Id == idDokter)
        {
            return &(da->data[i]);
        }
    }
    return NULL;
}

void readLineManual(char *buffer, int maxLen)
{
    int i = 0;
    int c;
    while (i < maxLen - 1)
    {
        c = getchar();
        if (c == '\n' || c == EOF)
        {
            break;
        }
        buffer[i] = (char)c;
        i++;
    }
    buffer[i] = '\0';
    if (c != '\n' && c != EOF)
    {
        while (getchar() != '\n' && getchar() != EOF)
            ;
    }
}

float readFloatInputManual()
{
    char buffer[50];
    readLineManual(buffer, sizeof(buffer));
    return parse_float(buffer);
}

int readIntegerInputManual()
{
    char buffer[20];
    readLineManual(buffer, sizeof(buffer));
    return parse_int(buffer);
}

boolean isPatientInAnyRoom(Akun *pasien, Denah *hospital)
{
    for (int i = 0; i < hospital->panjang; i++)
    {
        for (int j = 0; j < hospital->lebar; j++)
        {
            Ruangan *ruang = &hospital->grid[i][j];
            for (int k = 0; k < ruang->jumlahPasien; k++)
            {
                if (ruang->pasien[k].Id == pasien->Id)
                {
                    return true;
                }
            }
        }
    }
    return false;
}

boolean isPatientAlreadyInQueue(Akun *pasien, DoctorQueueMap *dqm)
{
    int i;
    for (i = 0; i < dqm->doctorQueues.capacity; i++)
    {
        if (dqm->doctorQueues.data[i].occupied)
        {
            LinkedListQueue *queueForDoctor = (LinkedListQueue *)dqm->doctorQueues.data[i].value;
            if (queueForDoctor != NULL)
            {
                NodeQueue *current = queueForDoctor->head;
                while (current != NULL)
                {
                    if (current->pasien->Id == pasien->Id)
                    {
                        return true;
                    }
                    current = current->next;
                }
            }
        }
    }
    return false;
}

void createDoctorQueueMap(DoctorQueueMap *dqm)
{
    createMapLinkedListQueue(&(dqm->doctorQueues));
}

void checkUpRegistration(Akun *pasien, DoctorQueueMap *dqm, Denah *hospital)
{
    if (!stringEquals(pasien->Role, "pasien"))
    {
        printf("Akses ditolak! Fitur ini hanya untuk pasien.\n");
        return;
    }
    if (isPatientInAnyRoom(pasien, hospital))
    {
        printf("Anda sudah berada di ruangan! Tidak dapat mendaftar check-up lagi.\n");
        return;
    }
    if (isPatientAlreadyInQueue(pasien, dqm))
    {
        printf("Anda sudah terdaftar dalam antrian check-up!\n");
        printf("Silakan selesaikan check-up yang sudah terdaftar terlebih dahulu.\n");
        return;
    }

    printf("Silakan masukkan data check-up Anda:\n");
    do
    {
        printf("Suhu Tubuh (Celcius): ");
        pasien->SuhuTubuh = readFloatInputManual();
        if (pasien->SuhuTubuh <= 0)
        {
            printf("Suhu tubuh harus berupa angka positif!\n");
        }
    } while (pasien->SuhuTubuh <= 0);

    do
    {
        printf("Tekanan Darah (sistol/diastol, contoh 120 80): ");
        char td_buffer[20];
        readLineManual(td_buffer, sizeof(td_buffer));
        int i = 0;
        char sistol_str[10];
        char diastol_str[10];
        int j = 0;

        for (i = 0; td_buffer[i] != ' ' && td_buffer[i] != '\0' && j < 9; i++)
        {
            sistol_str[j++] = td_buffer[i];
        }
        sistol_str[j] = '\0';
        pasien->TekananDarahSistolik = parse_int(sistol_str);

        j = 0;
        if (td_buffer[i] == ' ')
        {
            i++;
        }
        for (; td_buffer[i] != '\0' && j < 9; i++)
        {
            diastol_str[j++] = td_buffer[i];
        }
        diastol_str[j] = '\0';
        pasien->TekananDarahDiastolik = parse_int(diastol_str);

        if (pasien->TekananDarahSistolik <= 0 || pasien->TekananDarahDiastolik <= 0)
        {
            printf("Tekanan darah harus berupa angka positif!\n");
        }
    } while (pasien->TekananDarahSistolik <= 0 || pasien->TekananDarahDiastolik <= 0);

    do
    {
        printf("Detak Jantung (bpm): ");
        pasien->DetakJantung = readIntegerInputManual();
        if (pasien->DetakJantung <= 0)
        {
            printf("Detak jantung harus berupa angka positif!\n");
        }
    } while (pasien->DetakJantung <= 0);

    do
    {
        printf("Saturasi Oksigen (%%): ");
        pasien->SaturasiOksigen = readFloatInputManual();
        if (pasien->SaturasiOksigen <= 0 || pasien->SaturasiOksigen > 100)
        {
            printf("Saturasi oksigen harus antara 0 dan 100!\n");
        }
    } while (pasien->SaturasiOksigen <= 0 || pasien->SaturasiOksigen > 100);

    do
    {
        printf("Kadar Gula Darah (mg/dL): ");
        pasien->KadarGulaDarah = readIntegerInputManual();
        if (pasien->KadarGulaDarah <= 0)
        {
            printf("Kadar gula darah harus berupa angka positif!\n");
        }
    } while (pasien->KadarGulaDarah <= 0);

    do
    {
        printf("Berat Badan (kg): ");
        pasien->BeratBadan = readFloatInputManual();
        if (pasien->BeratBadan <= 0)
        {
            printf("Berat badan harus berupa angka positif!\n");
        }
    } while (pasien->BeratBadan <= 0);

    do
    {
        printf("Tinggi Badan (cm): ");
        pasien->TinggiBadan = readIntegerInputManual();
        if (pasien->TinggiBadan <= 0)
        {
            printf("Tinggi badan harus berupa angka positif!\n");
        }
    } while (pasien->TinggiBadan <= 0);

    do
    {
        printf("Kadar Kolestrol (mg/dL): ");
        pasien->KadarKolesterol = readIntegerInputManual();
        if (pasien->KadarKolesterol <= 0)
        {
            printf("Kadar kolesterol harus berupa angka positif!\n");
        }
    } while (pasien->KadarKolesterol <= 0);

    do
    {
        printf("Trombosit (ribu/µL): ");
        pasien->Trombosit = readIntegerInputManual();
        if (pasien->Trombosit <= 0)
        {
            printf("Trombosit harus berupa angka positif!\n");
        }
    } while (pasien->Trombosit <= 0);
    printf("\nBerikut adalah daftar dokter yang tersedia:\n");

    boolean foundDoctor = false;
    Akun *availableDoctors[100];
    int doctor_count = 0;

    for (int r = 0; r < hospital->panjang; r++)
    {
        for (int c = 0; c < hospital->lebar; c++)
        {
            if (hospital->grid[r][c].dokter != NULL)
            {
                Akun *dokter = hospital->grid[r][c].dokter;

                bool alreadyListed = false;
                for (int i = 0; i < doctor_count; i++)
                {
                    if (availableDoctors[i]->Id == dokter->Id)
                    {
                        alreadyListed = true;
                        break;
                    }
                }

                if (!alreadyListed)
                {
                    availableDoctors[doctor_count] = dokter;
                    doctor_count++;

                    LinkedListQueue *docQueue = (LinkedListQueue *)mapGetLinkedListQueue(&(dqm->doctorQueues), dokter->Id);
                    int queue_length = (docQueue != NULL) ? docQueue->length : 0;
                    int in_room = hospital->grid[r][c].jumlahPasien;
                    int antrian_di_luar = queue_length - in_room;
                    if (antrian_di_luar < 0) antrian_di_luar = 0;
                    char capDokterUsername[50];
                    strcpy(capDokterUsername, dokter->Username);
                    capitalizeCommand(capDokterUsername);

                    char spec_temp[50];
                    strcpy(spec_temp, "Umum");

                    char room_temp[12];
                    strcpy(room_temp, hospital->grid[r][c].kode);

                    if (antrian_di_luar >= hospital->grid[r][c].antrian.kapasitas) {
                        printf("%d. Dr. %s - Spesialisasi %s - Ruangan %s (Antrian: %d orang (penuh))\n",
                            doctor_count,
                            capDokterUsername,
                            spec_temp,
                            room_temp,
                            antrian_di_luar);
                    } else {
                        printf("%d. Dr. %s - Spesialisasi %s - Ruangan %s (Antrian: %d orang)\n",
                            doctor_count,
                            capDokterUsername,
                            spec_temp,
                            room_temp,
                            antrian_di_luar);
                    }
                    foundDoctor = true;
                }
            }
        }
    }

    if (!foundDoctor)
    {
        printf("Tidak ada dokter yang tersedia saat ini.\n");
        return;
    }

    int choice;
    do
    {
        printf("\nPilih dokter (1-%d): ", doctor_count);
        choice = readIntegerInputManual();
        if (choice < 1 || choice > doctor_count)
        {
            printf("Pilihan dokter tidak valid!\n");
        }
    } while (choice < 1 || choice > doctor_count);

    Akun *selectedDoctor = availableDoctors[choice - 1];

    LinkedListQueue *doctorQueue = (LinkedListQueue *)mapGetLinkedListQueue(&(dqm->doctorQueues), selectedDoctor->Id);
    if (doctorQueue == NULL)
    {
        doctorQueue = (LinkedListQueue *)malloc(sizeof(LinkedListQueue));
        if (doctorQueue == NULL)
        {
            fprintf(stderr, "Gagal alokasi memori untuk antrian dokter.\n");
            return;
        }
        createLinkedListQueue(doctorQueue);
        insertMapLinkedListQueue(&(dqm->doctorQueues), selectedDoctor->Id, doctorQueue);
    }
    int max_kapasitas_antrian = -1;
    char room_final[12];
    copyString(room_final, "Tidak Diketahui");
    bool found = false;
    for (int r = 0; r < hospital->panjang && !found; r++)
    {
        for (int c = 0; c < hospital->lebar && !found; c++)
        {
            Ruangan *ruang = &hospital->grid[r][c];
            if (ruang->dokter != NULL && ruang->dokter->Id == selectedDoctor->Id)
            {
                max_kapasitas_antrian = ruang->antrian.kapasitas;
                copyString(room_final, ruang->kode);
                found = true;
            }
        }
    }
    Ruangan *ruang_dokter = NULL;
    for (int r = 0; r < hospital->panjang && ruang_dokter == NULL; r++) {
        for (int c = 0; c < hospital->lebar && ruang_dokter == NULL; c++) {
            Ruangan *ruang = &hospital->grid[r][c];
            if (ruang->dokter != NULL && ruang->dokter->Id == selectedDoctor->Id) {
                ruang_dokter = ruang;
            }
        }
    }
    if (ruang_dokter != NULL) {
        if (ruang_dokter->jumlahPasien < hospital->kapasitasRuang) {
            ruang_dokter->pasien[ruang_dokter->jumlahPasien++] = *pasien;
            printf("\nPendaftaran check-up berhasil! Anda langsung masuk ke ruangan %s.\n", ruang_dokter->kode);
            return;
        }
        if (ruang_dokter->antrian.length >= ruang_dokter->antrian.kapasitas) {
            printf("Antrian pada dokter %s di ruangan %s sudah penuh!\n", selectedDoctor->Username, ruang_dokter->kode);
            return;
        }
    }
    enqueueLinkedListQueue(doctorQueue, pasien);

    int posisi = 1;
    NodeQueue *current = doctorQueue->head;
    while (current != NULL) {
        if (current->pasien->Id == pasien->Id) {
            break;
        }
        posisi++;
        current = current->next;
    }
    int posisi_antrian = posisi - ruang_dokter->jumlahPasien;
    if (posisi_antrian < 1) posisi_antrian = 1;
    printf("\nPendaftaran check-up berhasil!\n");
    char capDokterUsername[50];
    strcpy(capDokterUsername, selectedDoctor->Username);
    capitalizeCommand(capDokterUsername);
    printf("Anda terdaftar pada antrian Dr. %s di ruangan %s.\n", capDokterUsername, room_final);
    printf("Posisi antrian Anda: %d\n", posisi_antrian);
}

void displayPatientQueue(Akun *CurrentUser, DoctorQueueMap *dqm)
{
    if (!stringEquals(CurrentUser->Role, "pasien"))
    {
        printf("Akses ditolak! Fitur ini hanya untuk pasien.\n");
        return;
    }

    printf("--- Antrian Anda ---\n");
    boolean foundInQueue = false;

    int i;
    for (i = 0; i < dqm->doctorQueues.capacity; i++)
    {
        if (dqm->doctorQueues.data[i].occupied)
        {
            LinkedListQueue *queueForDoctor = (LinkedListQueue *)dqm->doctorQueues.data[i].value;
            if (queueForDoctor != NULL)
            {
                NodeQueue *current = queueForDoctor->head;
                int position = 1;
                while (current != NULL)
                {
                    if (current->pasien->Id == CurrentUser->Id)
                    {
                        Akun *doctor = findDoctorById(dqm->doctorQueues.data[i].key, &tabelAkun);
                        if (doctor != NULL)
                        {
                            char capDokterUsername[50];
                            strcpy(capDokterUsername, doctor->Username);
                            capitalizeCommand(capDokterUsername);
                            char capPasienUsername[50];
                            strcpy(capPasienUsername, CurrentUser->Username);
                            capitalizeCommand(capPasienUsername);
                            printf("Anda (%s) berada di antrian Dokter %s (ID: %d) pada posisi ke-%d.\n", capPasienUsername, capDokterUsername, doctor->Id, position);
                        }
                        else
                        {
                            char capPasienUsername[50];
                            strcpy(capPasienUsername, CurrentUser->Username);
                            capitalizeCommand(capPasienUsername);
                            printf("Anda (%s) berada di antrian dokter (ID: %d) pada posisi ke-%d.\n", capPasienUsername, dqm->doctorQueues.data[i].key, position);
                        }
                        foundInQueue = true;
                        break;
                    }
                    current = current->next;
                    position++;
                }
            }
        }
        if (foundInQueue)
        {
            break;
        }
    }

    if (!foundInQueue)
    {
        printf("Anda tidak sedang dalam antrian check-up manapun.\n");
    }
    printf("--------------------\n");
}

void freeDoctorQueueMap(DoctorQueueMap *dqm)
{
    int i;
    for (i = 0; i < dqm->doctorQueues.capacity; i++)
    {
        if (dqm->doctorQueues.data[i].occupied)
        {
            LinkedListQueue *queue = (LinkedListQueue *)dqm->doctorQueues.data[i].value;
            if (queue != NULL)
            {
                freeLinkedListQueue(queue);
                free(queue);
            }
        }
    }
    freeMapLinkedListQueue(&(dqm->doctorQueues));
}