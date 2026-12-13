#ifndef UTIL_H_INCLUDED
#define UTIL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

const int BATAS_ANGKA = 2147483647;

// colors
const string CYAN   = "\033[36m";
const string RED    = "\033[31m";
const string GREEN  = "\033[32m";
const string RESET  = "\033[0m";

int getTahun(string tanggalServis);
/* IS: tanggalServis berupa teks tanggal, idealnya YYYY-MM-DD.
   FS: Mengembalikan empat digit tahun, atau 0 jika panjang teks < 10. */
int getBulan(string tanggalServis);
/* IS: tanggalServis berupa teks tanggal, idealnya YYYY-MM-DD.
   FS: Mengembalikan angka bulan, atau 0 jika panjang teks < 10. */
int getHari(string tanggalServis);
/* IS: tanggalServis berupa teks tanggal, idealnya YYYY-MM-DD.
   FS: Mengembalikan angka hari, atau 0 jika panjang teks < 10. */
int daysInMonth(int year, int month);
/* IS: year adalah tahun dan month adalah nomor bulan.
   FS: Mengembalikan jumlah hari bulan itu (memperhitungkan kabisat), atau 0 jika bulan tidak valid. */


string formatAngka(long long nilai);
/* IS: nilai nominal tersedia.
   FS: Menghasilkan teks angka dengan pemisah ribuan titik. */
string rupiah(long long nilai);
/* IS: nilai nominal tersedia.
   FS: Menghasilkan teks "RP " dan angka berformat ribuan. */
bool parseNumber(const string &input, int &number);
/* IS: input adalah teks; number berisi nilai lama.
   FS: True dan number diperbarui jika angka desimal nonnegatif valid; selain itu false dan number tetap. */
bool readNumber(int &number);
/* IS: cin siap dibaca; number berisi nilai lama.
   FS: True dan number diisi jika token angka valid; selain itu false. */
bool readDate(string &date);
/* IS: cin siap dibaca.
   FS: date diisi tanggal valid dan true dikembalikan; false jika input gagal. */
bool isValidServiceType(const string &type);
/* IS: type berisi teks jenis.
   FS: True hanya untuk MESIN, BODY, atau KELISTRIKAN. */
string convertBulan(int bulan);
/* IS: bulan adalah nomor bulan.
   FS: Mengembalikan nama bulan berhuruf kapital, atau "-" jika di luar 1..12. */
string convertStrToUpper(string str);
/* IS: str adalah teks masukan.
   FS: Mengembalikan salinan str dengan huruf ASCII kecil diubah menjadi kapital. */
bool isValidTanggal(string tanggalServis);
/* IS: tanggalServis adalah teks masukan.
   FS: True jika format YYYY-MM-DD dan tanggal kalender valid sejak tahun 1900; selain itu false. */

// Kapasitas tabel berbasis array statis.
const int KOLOM_MAKS = 10;
const int BARIS_MAKS = 200;

/* Satu baris tabel dengan hingga KOLOM_MAKS sel teks.
   IS: Isi sel diisi pemanggil sebelum dicetak.
   FS: Setelah pengisian, sel menyimpan teks untuk masing-masing kolom. */
struct BarisTabel {
    string sel[KOLOM_MAKS];
};

void cetakGarisTabel(const int lebar[], int jumlah);
/* IS: lebar berisi jumlah karakter tiap kolom; jumlah adalah banyak kolom valid.
   FS: Mencetak batas horizontal tabel ke cout. */
void cetakBarisTabel(const string isi[], const int lebar[], const bool rataKanan[], int jumlah);
/* IS: isi, lebar, rataKanan masing-masing punya jumlah elemen valid; lebar >= 0.
   FS: Mencetak satu baris berbingkai ke cout; isi dikapitalisasi dan diratakan. */
void cetakTabel(const string header[], const BarisTabel baris[], int jumlahBaris, int jumlahKolom, const bool rataKanan[]);
/* IS: header dan rataKanan punya jumlahKolom elemen; baris punya jumlahBaris elemen;
       1 <= jumlahKolom <= KOLOM_MAKS dan jumlahBaris >= 0.
   FS: Mencetak tabel dengan lebar otomatis; jika jumlahKolom tidak valid, tidak mencetak. */
void cetakDetailTabel(const string label[], const string nilai[], int jumlah);
/* IS: label dan nilai masing-masing punya jumlah elemen; jumlah >= 0.
   FS: Mencetak tabel dua kolom FIELD/NILAI dengan lebar otomatis. */

#endif // UTIL_H_INCLUDED
