#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED
#include <iostream>
#include "util.h"
using namespace std;

/* Data identitas dan spesialisasi mekanik; IS: nilai anggota disiapkan pemanggil; FS: setelah diisi, anggota menyimpan ID, nama, dan spesialisasi. */
struct Mekanik{
    string id;
    string nama;
    string spesialisasi; // misal: "MESIN", "BODY", "KELISTRIKAN"
};
/* Data kendaraan dan pemilik; IS: nilai anggota disiapkan pemanggil; FS: setelah diisi, anggota menyimpan plat, merek, tahun, dan pemilik. */
struct Kendaraan{
    string platNomor; // misal: "B1234XYZ"
    string merek;
    int tahun;
    string pemilik;
};
/* Data work order dan biaya; IS: nilai anggota disiapkan pemanggil; FS: setelah diisi, anggota menyimpan ID, jenis, biaya, status, dan tanggal. */
struct Servis{
    int idWorkOrder; // Nomor work order (autogenerate)
    string jenis; // sama seperti spesialisasi mekanik, misal: "MESIN", "BODY", "KELISTRIKAN"
    int biayaJasa;
    int biayaSukuCadang;
    string status; // misal: "SELESAI", "PROSES" - Default status saat input adalah "PROSES"
    string tanggalServis; // misal: "2023-08-15"
};

typedef struct elmMekanik *adrMekanik;
/* Simpul list mekanik dengan tautan ke simpul berikutnya; IS: simpul belum diisi; FS: allocateMekanik mengisi info dan membuat next nullptr. */
struct elmMekanik{
    Mekanik info;
    adrMekanik next;
};
typedef struct elmKendaraan *adrKendaraan;
/* Simpul list kendaraan dengan tautan ke simpul berikutnya; IS: simpul belum diisi; FS: allocateKendaraan mengisi info dan membuat next nullptr. */
struct elmKendaraan{
    Kendaraan info;
    adrKendaraan next;
};
typedef struct elmServis *adrServis;
/* Simpul list ganda servis yang merujuk mekanik dan kendaraan; IS: simpul belum diisi; FS: allocateServis mengisi info/relasi dan membuat next/prev nullptr. */
struct elmServis{
    Servis info;
    adrServis next;
    adrServis prev;
    adrMekanik mekanik; // relasi ke mekanik yang menangani servis 
    adrKendaraan kendaraan; // relasi ke kendaraan yang diservis 
};

/* Kepala list tunggal mekanik; IS: first belum tentu terinisialisasi; FS: createListMekanik mengatur first nullptr. */
struct ListMekanik{
    adrMekanik first;
};
/* Kepala list tunggal kendaraan; IS: first belum tentu terinisialisasi; FS: createListKendaraan mengatur first nullptr. */
struct ListKendaraan{
    adrKendaraan first;
};
/* Kepala dan ekor list ganda servis; IS: first/last belum tentu terinisialisasi; FS: createListServis mengatur keduanya nullptr. */
struct ListServis{
    adrServis first;
    adrServis last;
};
// List.
void createListMekanik(ListMekanik &L);
/* IS: L belum tentu terinisialisasi.
   FS: L.first menjadi nullptr. */
void createListKendaraan(ListKendaraan &L);
/* IS: L belum tentu terinisialisasi.
   FS: L.first menjadi nullptr. */
void createListServis(ListServis &L);
/* IS: L belum tentu terinisialisasi.
   FS: L.first dan L.last menjadi nullptr. */
// Allocate
adrMekanik allocateMekanik(Mekanik x);
/* IS: x berisi data mekanik.
   FS: Mengembalikan simpul baru berisi x dengan next nullptr. */
adrKendaraan allocateKendaraan(Kendaraan x);
/* IS: x berisi data kendaraan.
   FS: Mengembalikan simpul baru berisi x dengan next nullptr. */
adrServis allocateServis(Servis x, adrMekanik m, adrKendaraan k);
/* IS: x berisi servis; m dan k adalah alamat relasinya.
   FS: Mengembalikan simpul baru dengan info/relasi terisi dan next/prev nullptr. */
// isEmpty
bool isEmptyMekanik(ListMekanik L);
/* IS: L terinisialisasi.
   FS: True jika L.first nullptr; L tetap. */
bool isEmptyKendaraan(ListKendaraan L);
/* IS: L terinisialisasi.
   FS: True jika L.first nullptr; L tetap. */
bool isEmptyServis(ListServis L);
/* IS: L terinisialisasi.
   FS: True jika L.first nullptr; L tetap. */

// isRelated
bool isMekanikKendaraanBerelasi(ListServis L, string idMekanik, string platNomor);
/* IS: L terinisialisasi dengan relasi mekanik dan kendaraan valid.
   FS: Mengembalikan true jika terdapat minimal satu servis yang menghubungkan idMekanik dan platNomor; selain itu false. */

// insert functions
void insertFirstMekanik(ListMekanik &L, adrMekanik p);
/* IS: L terinisialisasi dan p simpul terlepas.
   FS: p menjadi simpul pertama L. */

void insertLastKendaraan(ListKendaraan &L, adrKendaraan p);
/* IS: L terinisialisasi dan p simpul terlepas.
   FS: p menjadi simpul terakhir L. */

void insertLastServis(ListServis &L, adrServis p);
/* IS: L terinisialisasi dan p simpul terlepas.
   FS: p menjadi simpul terakhir; first/last/prev terbarui. */

// delete functions
void deleteFirstMekanik(ListMekanik &L, adrMekanik &p);
/* IS: L terinisialisasi.
   FS: Simpul pertama dilepas ke p, atau p nullptr jika kosong; pemanggil membebaskan p. */
void deleteLastMekanik(ListMekanik &L, adrMekanik &p);
/* IS: L terinisialisasi.
   FS: Simpul terakhir dilepas ke p, atau p nullptr jika kosong; pemanggil membebaskan p. */
void deleteAfterMekanik(ListMekanik &L, adrMekanik &p, adrMekanik prec);
/* IS: prec simpul L atau nullptr.
   FS: Simpul sesudah prec dilepas ke p, atau p nullptr jika tidak ada. */
void deleteFirstKendaraan(ListKendaraan &L, adrKendaraan &p);
/* IS: L terinisialisasi.
   FS: Simpul pertama dilepas ke p, atau p nullptr jika kosong; pemanggil membebaskan p. */
void deleteLastKendaraan(ListKendaraan &L, adrKendaraan &p);
/* IS: L terinisialisasi.
   FS: Simpul terakhir dilepas ke p, atau p nullptr jika kosong; pemanggil membebaskan p. */
void deleteAfterKendaraan(ListKendaraan &L, adrKendaraan &p, adrKendaraan prec);
/* IS: prec simpul L atau nullptr.
   FS: Simpul sesudah prec dilepas ke p, atau p nullptr jika tidak ada. */
void deleteFirstServis(ListServis &L, adrServis &p);
/* IS: L terinisialisasi.
   FS: Simpul pertama dilepas ke p atau p nullptr jika kosong; first/last/prev terbarui. */
void deleteLastServis(ListServis &L, adrServis &p);
/* IS: L terinisialisasi.
   FS: Simpul terakhir dilepas ke p atau p nullptr jika kosong; first/last/next terbarui. */
void deleteAfterServis(ListServis &L, adrServis &p, adrServis prec);
/* IS: prec simpul L atau nullptr.
   FS: Simpul sesudah prec dilepas ke p atau p nullptr; tautan ganda dan last terbarui. */

void deleteServisByKendaraan(ListServis &L, string platNomor);
/* IS: L terinisialisasi dan relasi kendaraan tiap servis valid.
   FS: Semua simpul servis berplat sesuai dihapus dan dibebaskan; indeks BST tidak diperbarui. */

adrKendaraan findKendaraanByPlatNomor(ListKendaraan L, string platNomor);
/* IS: L terinisialisasi.
   FS: Mengembalikan simpul berplat sesuai atau nullptr; L tetap. */
adrMekanik findMekanikBySpesialisasi(ListMekanik L, string spesialisasi);
/* IS: L terinisialisasi.
   FS: Mengembalikan simpul pertama dengan spesialisasi sesuai atau nullptr; L tetap. */
adrMekanik findMekanikById(ListMekanik L, string id);
/* IS: L terinisialisasi.
   FS: Mengembalikan simpul ber-ID sesuai atau nullptr; L tetap. */
adrServis findServisByIdWO(ListServis L, int key);
/* IS: L terinisialisasi.
   FS: Mengembalikan simpul ber-ID WO sesuai atau nullptr; L tetap. */
adrServis lastServisByKendaraan(ListServis LS, string platNomor);
/* IS: LS terinisialisasi.
   FS: Mengembalikan servis paling akhir menurut urutan list untuk plat atau nullptr; LS tetap. */
adrServis lastServisSelesaiByKendaraan(ListServis LS, string platNomor);
/* IS: LS terinisialisasi.
   FS: Mengembalikan servis SELESAI paling akhir menurut urutan list untuk plat atau nullptr; LS tetap. */


//counting functions

int countMekanik(ListMekanik L);
/* IS: L terinisialisasi.
   FS: Mengembalikan banyak simpul mekanik; L tetap. */
int countKendaraan(ListKendaraan L);
/* IS: L terinisialisasi.
   FS: Mengembalikan banyak simpul kendaraan; L tetap. */
int countServis(ListServis L);
/* IS: L terinisialisasi.
   FS: Mengembalikan banyak simpul servis; L tetap. */

int hitungBanyakServisByMekanik(ListServis LS, string idMekanik);
/* IS: LS terinisialisasi dengan relasi mekanik valid.
   FS: Mengembalikan jumlah servis milik ID mekanik. */

int hitungBanyakServisByKendaraan(ListServis LS, string platNomor);
/* IS: LS terinisialisasi dengan relasi kendaraan valid.
   FS: Mengembalikan jumlah servis untuk plat. */

int hitungBanyakServisByJenis(ListServis LS, string jenisServis);
/* IS: LS terinisialisasi.
   FS: Mengembalikan jumlah servis dengan jenis sesuai. */



int countServisByStatus(ListServis LS, string status);
/* IS: LS terinisialisasi.
   FS: Mengembalikan jumlah servis berstatus sesuai. */
int countServisByBulan(ListServis LS, int bulan);
/* IS: LS terinisialisasi.
   FS: Mengembalikan jumlah servis pada bulan tersebut, dari seluruh tahun. */

long long hitungTotalBiaya(adrServis p);
/* IS: p menunjuk simpul servis valid.
   FS: Mengembalikan biaya jasa ditambah biaya suku cadang sebagai long long. */

// util buat tanggal servis
string stringBulanServis(adrServis p);
/* IS: p menunjuk servis dengan tanggal valid.
   FS: Mengembalikan nama bulan servis. */
int intBulanServis(adrServis p);
/* IS: p menunjuk servis dengan tanggal valid.
   FS: Mengembalikan nomor bulan servis. */


#endif // MLL_H_INCLUDED
