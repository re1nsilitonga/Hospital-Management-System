/*
 * pasien.h
 *
 * Deklarasi fungsi-fungsi terkait fitur pasien, seperti melihat status antrian,
 * skip antrian, dan cancel antrian pada sistem rumah sakit.
 *
 * Penulis: Tim IF1210 Tubes 2025
 * Copyright (c) 2025 IF1210 K01
 */

#ifndef PASIEN_H
#define PASIEN_H

#include "user.h"
#include "denah.h"

/**
 * Menampilkan status antrian pasien saat ini.
 */
void antrianSaya(Denah *hospital, Akun *CurrentUser, boolean isLogin);

/**
 * Memindahkan pasien ke posisi terdepan antrian jika memungkinkan.
 */
void skipAntrian(Denah *hospital, Akun *CurrentUser, boolean isLogin);

/**
 * Membatalkan antrian pasien dari antrian dokter.
 */
void cancelAntrian(Denah *hospital, Akun *CurrentUser, boolean isLogin);

#endif