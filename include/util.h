#ifndef UTIL_H_INCLUDED
#define UTIL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

const int BATAS_ANGKA = 2147483647;

// colors
const string BLUE   = "\033[34m";
const string RED    = "\033[31m";
const string GREEN  = "\033[32m";
const string RESET  = "\033[0m";

// YYYY-MM-DD
int getTahun(string tanggalServis);
int getBulan(string tanggalServis);
int getHari(string tanggalServis);
int daysInMonth(int year, int month);


string convertBulan(int bulan);
string convertStrToUpper(string str);
bool isValidTanggal(string tanggalServis);

// Tabel sederhana berbasis array statis
const int KOLOM_MAKS = 10;
const int BARIS_MAKS = 200;

struct BarisTabel {
    string sel[KOLOM_MAKS];
};

void cetakGarisTabel(const int lebar[], int jumlah);
void cetakBarisTabel(const string isi[], const int lebar[], const bool rataKanan[], int jumlah);
void cetakTabel(const string header[], const BarisTabel baris[], int jumlahBaris, int jumlahKolom, const bool rataKanan[]);
void cetakDetailTabel(const string label[], const string nilai[], int jumlah);

#endif // UTIL_H_INCLUDED
