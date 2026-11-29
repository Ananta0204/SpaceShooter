#include "tampilan.h"
#include "config.h"
#include "logika.h"
#include <ncurses.h>
#include <string>

using namespace std;

// Tampilkan teks rata tengah secara horizontal pada baris y.
void gambarTeksTengah(int y, string teks, int warna) {
    int x = (LAYAR_W - (int)teks.length()) / 2;
    if (x < 0) x = 0;
    attron(COLOR_PAIR(warna) | A_BOLD);
    mvprintw(y, x, "%s", teks.c_str());
    attroff(COLOR_PAIR(warna) | A_BOLD);
}

// Gambar garis pinggir kotak area bermain.
void gambarBingkai() {
    attron(COLOR_PAIR(4) | A_BOLD);
    for (int i = 0; i < LEBAR; i++) {
        mvaddch(OFFY - 1,      OFFX + i, ACS_HLINE);
        mvaddch(OFFY + TINGGI, OFFX + i, ACS_HLINE);
    }
    for (int i = 0; i < TINGGI; i++) {
        mvaddch(OFFY + i, OFFX - 1,     ACS_VLINE);
        mvaddch(OFFY + i, OFFX + LEBAR, ACS_VLINE);
    }
    mvaddch(OFFY - 1,      OFFX - 1,     ACS_ULCORNER);
    mvaddch(OFFY - 1,      OFFX + LEBAR, ACS_URCORNER);
    mvaddch(OFFY + TINGGI, OFFX - 1,     ACS_LLCORNER);
    mvaddch(OFFY + TINGGI, OFFX + LEBAR, ACS_LRCORNER);
    attroff(COLOR_PAIR(4) | A_BOLD);
}

// Gambar satu frame penuh: skor, bingkai, musuh biasa, peluru, dan pesawat.
void gambarSemua() {
    erase();

    mvprintw(0, OFFX, "WAVE: %d   SKOR: %05d   REKOR: %05d   HP: ", gelombang, skor, papanSkor[0]);
    for (int i = 0; i < NYAWA_AWAL; i++) {
        if (i < nyawa) {
            attron(COLOR_PAIR(1) | A_BOLD); printw("♥"); attroff(COLOR_PAIR(1) | A_BOLD);
        } else {
            attron(COLOR_PAIR(1));          printw("♡"); attroff(COLOR_PAIR(1));
        }
    }
    printw(" (%d/10)", nyawa);

    gambarBingkai();

    attron(COLOR_PAIR(1) | A_BOLD);
    for (int i = 0; i < MAX_MUSUH; i++) {
        if (!musuh[i].aktif) continue;
        if (musuh[i].y     >= 0 && musuh[i].y     < TINGGI) mvprintw(OFFY + musuh[i].y,     OFFX + musuh[i].x, "\\===/");
        if (musuh[i].y + 1 >= 0 && musuh[i].y + 1 < TINGGI) mvprintw(OFFY + musuh[i].y + 1, OFFX + musuh[i].x, " \\V/ ");
    }
    attroff(COLOR_PAIR(1) | A_BOLD);

    attron(COLOR_PAIR(2) | A_BOLD);
    for (int i = 0; i < MAX_PELURU; i++)
        if (peluru[i].aktif) mvaddch(OFFY + peluru[i].y, OFFX + peluru[i].x, '|');
    attroff(COLOR_PAIR(2) | A_BOLD);

    if (kebal == 0 || (kebal / 3) % 2 == 0) {
        attron(COLOR_PAIR(3) | A_BOLD);
        mvprintw(OFFY + py,     OFFX + px, "  ^  ");
        mvprintw(OFFY + py + 1, OFFX + px, " /|\\ ");
        mvprintw(OFFY + py + 2, OFFX + px, "/_|_\\");
        attroff(COLOR_PAIR(3) | A_BOLD);
    }

    mvprintw(OFFY + TINGGI + 1, OFFX, "WASD/Panah: Gerak | SPASI: Tembak | Q: Keluar");
    refresh();
}

// Tampilkan daftar 5 skor tertinggi mulai dari baris tertentu.
void tampilPapanSkor(int baris) {
    gambarTeksTengah(baris, "=== 5 SKOR TERTINGGI ===", 2);
    for (int i = 0; i < JUMLAH_SKOR; i++)
        gambarTeksTengah(baris + 2 + i, to_string(i + 1) + ". " + to_string(papanSkor[i]), 6);
}

// Menu awal versi sederhana (tanpa judul ASCII besar dan tanpa animasi bintang).
bool tampilMenu() {
    timeout(-1);
    int pilihan = 0;

    while (true) {
        erase();

        int y = (LAYAR_H - 14) / 2;
        if (y < 1) y = 1;

        gambarTeksTengah(y, "=== SPACE SHOOTER ===", 4);
        tampilPapanSkor(y + 2);

        if (pilihan == 0) {
            gambarTeksTengah(y + 10, "[ > PLAY < ]", 2);
            gambarTeksTengah(y + 11, "[   EXIT   ]", 6);
        } else {
            gambarTeksTengah(y + 10, "[   PLAY   ]", 6);
            gambarTeksTengah(y + 11, "[ > EXIT < ]", 2);
        }

        gambarTeksTengah(y + 13, "W/S atau Panah: Pilih   |   ENTER: Konfirmasi", 6);
        refresh();

        int t = getch();
        if (t == KEY_UP || t == 'w' || t == 'W' || t == KEY_DOWN || t == 's' || t == 'S')
            pilihan = 1 - pilihan;
        else if (t == '\n' || t == '\r' || t == KEY_ENTER) return (pilihan == 0);
        else if (t == 'q'  || t == 'Q') return false;
    }
}

// Layar Game Over versi sederhana (tampilan kotak & judul ASCII menyusul).
void tampilGameOver() {
    timeout(-1);
    erase();

    int startY = (LAYAR_H - 16) / 2;
    if (startY < 2) startY = 2;

    if (berhenti) gambarTeksTengah(startY, "=== PERMAINAN DIHENTIKAN ===", 2);
    else          gambarTeksTengah(startY, "=== GAME OVER ===", 1);

    gambarTeksTengah(startY + 2, "Skor Akhir    : " + to_string(skor), 6);
    gambarTeksTengah(startY + 3, "Wave Tercapai : " + to_string(gelombang), 6);
    if (rekorBaru && skor > 0) {
        gambarTeksTengah(startY + 5, "*** SELAMAT! REKOR BARU! ***", 2);
    }

    tampilPapanSkor(startY + 7);
    gambarTeksTengah(startY + 15, "Tekan ENTER untuk kembali ke Menu Utama...", 4);
    refresh();

    while (true) {
        int t = getch();
        if (t == '\n' || t == '\r' || t == KEY_ENTER || t == ' ') break;
    }
}