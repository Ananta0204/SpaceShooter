#include "logika.h"
#include "config.h"
#include "audio.h"
#include <ncurses.h>
#include <cstdlib>

// TODO: Animasi bintang di latar belakang.
void inisialisasiBintang(int w, int h) {
    (void)w;
    (void)h;
}

// TODO: Gerakkan bintang di latar belakang.
void gerakBintang(int w, int h) {
    (void)w;
    (void)h;
}

// Kosongkan peluru dan musuh, lalu kembalikan skor, nyawa, dan posisi ke awal.
void resetGame() {
    for (int i = 0; i < MAX_PELURU; i++) peluru[i].aktif = false;
    for (int i = 0; i < MAX_MUSUH; i++)  musuh[i].aktif  = false;

    px             = LEBAR / 2 - 2;
    py             = TINGGI - 4;
    skor           = 0;
    nyawa          = NYAWA_AWAL;
    kebal          = 0;
    jedaTembak     = 0;
    frame          = 0;
    rekorBaru      = false;
    gelombang      = 1;
    targetSkorWave = 100;
    berhenti       = false;
    boss.aktif     = false;
}

// Cari slot peluru yang kosong, lalu munculkan di depan moncong pesawat.
void tembak() {
    if (jedaTembak > 0) return;
    for (int i = 0; i < MAX_PELURU; i++) {
        if (!peluru[i].aktif) {
            peluru[i].x     = px + 2;
            peluru[i].y     = py - 1;
            peluru[i].aktif = true;
            jedaTembak     = 3;
            return;
        }
    }
}

// TODO: Fitur peluru musuh untuk gelombang lanjut.
void musuhTembak(int x, int y, int arahX) {
    (void)x;
    (void)y;
    (void)arahX;
}

// TODO: Fitur kemunculan Boss di gelombang ke-3.
void buatBoss() {
}

// Kurangi nyawa pemain dan aktifkan kebal sementara agar tidak langsung habis.
void kenaHit(int damage) {
    if (kebal > 0) return;
    nyawa -= damage;
    if (nyawa < 0) nyawa = 0;
    kebal = 25;
    flash();
}

// Cek tabrakan peluru dengan musuh biasa dan badan musuh dengan pemain.
void cekTabrakan() {
    for (int i = 0; i < MAX_PELURU; i++) {
        if (!peluru[i].aktif) continue;

        for (int j = 0; j < MAX_MUSUH; j++) {
            if (musuh[j].aktif &&
                peluru[i].x >= musuh[j].x && peluru[i].x < musuh[j].x + 5 &&
                peluru[i].y >= musuh[j].y && peluru[i].y < musuh[j].y + 2) {
                peluru[i].aktif = false;
                musuh[j].aktif  = false;
                skor += 10;
                break;
            }
        }
    }

    for (int j = 0; j < MAX_MUSUH; j++) {
        if (musuh[j].aktif &&
            musuh[j].x < px + 5 && musuh[j].x + 5 > px &&
            musuh[j].y < py + 3 && musuh[j].y + 2 > py) {
            musuh[j].aktif = false;
            kenaHit(1);
        }
    }
}

// Munculkan musuh biasa di posisi x acak sesuai interval gelombang.
void munculkanMusuh() {
    int interval = 18 - (gelombang - 1) * 3;
    if (interval < 6) interval = 6;
    if (frame % interval != 0) return;

    for (int i = 0; i < MAX_MUSUH; i++) {
        if (!musuh[i].aktif) {
            musuh[i].hp    = 1;
            musuh[i].x     = rand() % (LEBAR - 5);
            musuh[i].y     = 0;
            musuh[i].aktif = true;
            return;
        }
    }
}

// Gerakkan peluru pemain ke atas tiap frame.
void gerakPeluru() {
    for (int i = 0; i < MAX_PELURU; i++) {
        if (peluru[i].aktif) {
            peluru[i].y--;
            if (peluru[i].y < 0) peluru[i].aktif = false;
        }
    }
    cekTabrakan();
}

// Turunkan musuh biasa tiap beberapa frame.
void gerakMusuh() {
    int kecepatan = 6 - (gelombang - 1);
    if (kecepatan < 2) kecepatan = 2;

    if (frame % kecepatan == 0) {
        for (int i = 0; i < MAX_MUSUH; i++) {
            if (!musuh[i].aktif) continue;
            musuh[i].y++;
            if (musuh[i].y >= TINGGI) musuh[i].aktif = false;
        }
    }
    cekTabrakan();
}

// TODO: Logika gerakan dan serangan Boss 30 detik.
void gerakBoss() {
}