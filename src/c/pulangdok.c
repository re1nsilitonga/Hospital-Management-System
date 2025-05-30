#include "pulangdok.h"

<<<<<<< HEAD
void PulangDok(Akun *CurrentUser, boolean isLogin, Denah *hospital, DataPerutPasien *DaPerutPasien, MapObatPenyakit *mapObatPenyakit, MapObat *mapObat, dataPenyakit *dataPenyakit, dataAkun *da, MapLinkedListQueue *mapDoctorQueue)
{
    if (!isLogin)
    {
=======
void PulangDok(Akun *CurrentUser, boolean isLogin, Denah *hospital, DataPerutPasien *DaPerutPasien, MapObatPenyakit *mapObatPenyakit, MapObat *mapObat, dataPenyakit *dataPenyakit, dataAkun *da, MapLinkedListQueue *mapDoctorQueue) {
    if (!isLogin) {
>>>>>>> 7d51f1480126b89878264afb7a43f6b9c75001b0
        printf("Silakan log in terlebih dahulu untuk mengakses menu ini.\n");
        return;
    }

    if (strcmp(CurrentUser->Role, "pasien") != 0)
    {
        printf("Menu ini hanya dapat diakses oleh pasien!\n");
        return;
    }

    if (strcmp(CurrentUser->RiwayatPenyakit, "") == 0 || strcmp(CurrentUser->RiwayatPenyakit, "Tidak ada diagnosis yang cocok") == 0)
    {
        printf("Kamu belum menerima diagnosis apapun dari dokter, jangan buru-buru pulang!\n");
        return;
    }

    int idxPasien = -1;
    for (int i = 0; i < da->jumlah; i++)
    {
        if (da->data[i].Id == CurrentUser->Id)
        {
            idxPasien = i;
            break;
        }
    }

    if (idxPasien == -1)
    {
        printf("Data pasien tidak ditemukan!\n");
        return;
    }

    int idxPerut = -1;
    for (int i = 0; i < DaPerutPasien->jumlah; i++)
    {
        if (DaPerutPasien->data[i].IdPasien == CurrentUser->Id)
        {
            idxPerut = i;
            break;
        }
    }

    if (idxPerut == -1)
    {
        printf("Data perut pasien kosong!\n");
        printf("Kemungkinan besar kamu belum minum obat apapun.\n");
        return;
    }

    Obat urutanDiminum[MaxEl];
    int jumlahDiminum = 0;

    Stack stackSementara;
    CreateEmpty(&stackSementara);

    while (!IsEmpty(DaPerutPasien->data[idxPerut].Perut))
    {
        Obat temp;
        Pop(&(DaPerutPasien->data[idxPerut].Perut), &temp);
        Push(&stackSementara, temp);
    }

    while (!IsEmpty(stackSementara))
    {
        Obat temp;
        Pop(&stackSementara, &temp);
        Push(&(DaPerutPasien->data[idxPerut].Perut), temp);
        urutanDiminum[jumlahDiminum] = temp;
        jumlahDiminum++;
    }

    // Dapatkan urutan obat yang benar berdasarkan penyakit pasien
    Obat urutanBenar[MaxEl];
    int jumlahUrutanBenar = 0;
    GetUrutanObatByPenyakitFromMap(da->data[idxPasien].RiwayatPenyakit, mapObatPenyakit, mapObat, dataPenyakit, urutanBenar, &jumlahUrutanBenar);

    if (jumlahDiminum == 0)
    {
        printf("Kamu belum minum obat apapun!\n");
        return;
    }

    boolean semuaObatDiminum = true;
    char obatBelumDiminum[1000] = "";
    int obatDiperlukanDitemukan[MaxEl];

    for (int i = 0; i < jumlahUrutanBenar; i++)
    {
        boolean obatDitemukan = false;
        obatDiperlukanDitemukan[i] = -1; // -1 berarti belum ditemukan

        for (int j = 0; j < jumlahDiminum; j++)
        {
            if (urutanDiminum[j].id == urutanBenar[i].id)
            {
                obatDitemukan = true;
                obatDiperlukanDitemukan[i] = j;
                break;
            }
        }

        if (!obatDitemukan)
        {
            semuaObatDiminum = false;
            if (strlen(obatBelumDiminum) > 0)
            {
                strcat(obatBelumDiminum, ", ");
            }
            strcat(obatBelumDiminum, urutanBenar[i].nama);
        }
    }

    if (!semuaObatDiminum)
    {
        printf("Masih ada obat yang belum kamu habiskan: %s\n", obatBelumDiminum);
        printf("Minum semuanya dulu yukk!\n");
        return;
    }

    boolean urutanBenarFlag = true;
    int posisiSalahObat = -1;

    for (int i = 1; i < jumlahUrutanBenar; i++)
    {
        int posisiSebelumnya = obatDiperlukanDitemukan[i - 1];
        int posisiSekarang = obatDiperlukanDitemukan[i];

        if (posisiSekarang < posisiSebelumnya)
        {
            urutanBenarFlag = false;
            posisiSalahObat = i;
            break;
        }
    }

    if (!urutanBenarFlag)
    {
        printf("Maaf, tapi kamu masih belum bisa pulang!\n");
        printf("Urutan peminuman obat yang diharapkan:\n");

        for (int i = 0; i < jumlahUrutanBenar; i++)
        {
            printf("%s", urutanBenar[i].nama);
            if (i < jumlahUrutanBenar - 1)
            {
                printf(" -> ");
            }
        }
        printf("\n");

        printf("Urutan obat yang kamu minum :\n");

        for (int i = 0; i < jumlahUrutanBenar; i++)
        {
            int posisi = obatDiperlukanDitemukan[i];
            if (i == posisiSalahObat)
            {
                printf("**%s** (posisi ke-%d)", urutanBenar[i].nama, posisi + 1);
            }
            else
            {
                printf("%s (posisi ke-%d)", urutanBenar[i].nama, posisi + 1);
            }
            if (i < jumlahUrutanBenar - 1)
            {
                printf(" -> ");
            }
        }
        printf("\n");

        printf("Silahkan kunjungi dokter untuk meminta penawar yang sesuai!\n");
        return;
    }

    printf("Selamat! Kamu sudah dinyatakan sembuh oleh dokter. Silahkan pulang dan semoga sehat selalu!\n");

    // Reset akun pasien
    copyString(CurrentUser->RiwayatPenyakit, "");
    CurrentUser->SuhuTubuh = -1;
    CurrentUser->TekananDarahSistolik = -1;
    CurrentUser->TekananDarahDiastolik = -1;
    CurrentUser->DetakJantung = -1;
    CurrentUser->SaturasiOksigen = -1;
    CurrentUser->KadarGulaDarah = -1;
    CurrentUser->BeratBadan = -1;
    CurrentUser->TinggiBadan = -1;
    CurrentUser->KadarKolesterol = -1;
    CurrentUser->Trombosit = -1;
    CurrentUser->inventoryObat.jumlah = 0;

    // Hapus pasien dari antrian
    for (int i = 0; i < hospital->panjang; i++)
    {
        for (int j = 0; j < hospital->lebar; j++)
        {
            Ruangan *ruang = &hospital->grid[i][j];
            if (ruang->dokter != NULL && ruang->dokter->Id == CurrentUser->Id)
            {
                for (int k = 0; k < ruang->jumlahPasien; k++)
                {
                    if (ruang->pasien[k].Id == CurrentUser->Id)
                    {
                        for (int l = k; l < ruang->jumlahPasien - 1; l++)
                        {
                            ruang->pasien[l] = ruang->pasien[l + 1];
                        }
                        ruang->jumlahPasien--;
                        break;
                    }
                }
                if (ruang->antrian.length > 0)
                {
                    Akun *nextPasien = ruang->antrian.pasien[0];
                    // Geser antrian ke kiri
                    for (int m = 0; m < ruang->antrian.length - 1; m++)
                    {
                        ruang->antrian.pasien[m] = ruang->antrian.pasien[m + 1];
                    }
                    ruang->antrian.length--;
                    ruang->pasien[ruang->jumlahPasien++] = *nextPasien;
                }
                // Dequeue dari antrian diagnosis dokter
                LinkedListQueue *doctorQueue = mapGetLinkedListQueue(mapDoctorQueue, ruang->dokter->Id);
<<<<<<< HEAD
                if (doctorQueue != NULL)
                {
=======
                if (doctorQueue != NULL) {
>>>>>>> 7d51f1480126b89878264afb7a43f6b9c75001b0
                    dequeueLinkedListQueue(doctorQueue);
                }
                break;
            }
        }
    }
}

void GetUrutanObatByPenyakitFromMap(char *namaPenyakit, MapObatPenyakit *mapObatPenyakit, MapObat *mapObat, dataPenyakit *dataPenyakit, Obat *urutanObat, int *jumlahUrutan)
{
    ObatPenyakit obatSementara[MaxEl];
    int jumlahSementara = 0;

    int idPenyakitPasien = -1;
    for (int i = 0; i < dataPenyakit->jumlah; i++)
    {
        if (strcmp(dataPenyakit->data[i].NamaPenyakit, namaPenyakit) == 0)
        {
            idPenyakitPasien = dataPenyakit->data[i].Id;
            break;
        }
    }

    if (idPenyakitPasien == -1)
    {
        *jumlahUrutan = 0;
        return;
    }

    for (int i = 0; i < mapObatPenyakit->capacity; i++)
    {
        if (mapObatPenyakit->data[i].occupied)
        {
            ObatPenyakit *relasi = mapObatPenyakit->data[i].value;

            if (relasi->penyakit.Id == idPenyakitPasien)
            {
                Obat *obatLengkap = mapGetObat(mapObat, relasi->obat.id);
                if (obatLengkap != NULL)
                {
                    obatSementara[jumlahSementara].obat = *obatLengkap;
                    obatSementara[jumlahSementara].penyakit = relasi->penyakit;
                    obatSementara[jumlahSementara].urutan_minum = relasi->urutan_minum;
                    jumlahSementara++;
                }
            }
        }
    }

    for (int i = 0; i < jumlahSementara - 1; i++)
    {
        for (int j = 0; j < jumlahSementara - i - 1; j++)
        {
            if (obatSementara[j].urutan_minum > obatSementara[j + 1].urutan_minum)
            {
                ObatPenyakit temp = obatSementara[j];
                obatSementara[j] = obatSementara[j + 1];
                obatSementara[j + 1] = temp;
            }
        }
    }

    *jumlahUrutan = jumlahSementara;
    for (int i = 0; i < jumlahSementara; i++)
    {
        urutanObat[i] = obatSementara[i].obat;
    }
}