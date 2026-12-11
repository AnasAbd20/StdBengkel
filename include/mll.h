#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED
#include <iostream>
#include "util.h"
using namespace std;

struct Mekanik{
    string id;
    string nama;
    string spesialisasi; // misal: "MESIN", "BODY", "KELISTRIKAN"
};
struct Kendaraan{
    string platNomor; // misal: "B1234XYZ"
    string merek;
    int tahun;
    string pemilik;
};
struct Servis{
    int idWorkOrder; // Nomor work order (autogenerate)
    string jenis; // sama seperti spesialisasi mekanik, misal: "MESIN", "BODY", "KELISTRIKAN"
    int biayaJasa;
    int biayaSukuCadang;
    string status; // misal: "SELESAI", "PROSES" - Default status saat input adalah "PROSES"
    string tanggalServis; // misal: "2023-08-15"
};

typedef struct elmMekanik *adrMekanik;
struct elmMekanik{
    Mekanik info;
    adrMekanik next;
};
typedef struct elmKendaraan *adrKendaraan;
struct elmKendaraan{
    Kendaraan info;
    adrKendaraan next;
};
typedef struct elmServis *adrServis;
struct elmServis{
    Servis info;
    adrServis next;
    adrServis prev;
    adrMekanik mekanik; // relasi ke mekanik yang menangani servis 
    adrKendaraan kendaraan; // relasi ke kendaraan yang diservis 
};

struct ListMekanik{
    adrMekanik first;
};
struct ListKendaraan{
    adrKendaraan first;
};
struct ListServis{
    adrServis first;
    adrServis last;
};
// List.
void createListMekanik(ListMekanik &L);
/*  IS: ...
    FS: ...
*/
void createListKendaraan(ListKendaraan &L);
void createListServis(ListServis &L);
// Allocate
adrMekanik allocateMekanik(Mekanik x);
adrKendaraan allocateKendaraan(Kendaraan x);
adrServis allocateServis(Servis x, adrMekanik m, adrKendaraan k);
// isEmpty
bool isEmptyMekanik(ListMekanik L);
bool isEmptyKendaraan(ListKendaraan L);
bool isEmptyServis(ListServis L);

// insert functions
void insertFirstMekanik(ListMekanik &L, adrMekanik p);

void insertLastKendaraan(ListKendaraan &L, adrKendaraan p);

void insertLastServis(ListServis &L, adrServis p);
void insertAfterServis(ListServis &L, adrServis p, adrServis prec);

// delete functions
void deleteFirstMekanik(ListMekanik &L, adrMekanik &p);
void deleteLastMekanik(ListMekanik &L, adrMekanik &p);
void deleteAfterMekanik(ListMekanik &L, adrMekanik &p, adrMekanik prec);
void deleteFirstKendaraan(ListKendaraan &L, adrKendaraan &p);
void deleteLastKendaraan(ListKendaraan &L, adrKendaraan &p);
void deleteAfterKendaraan(ListKendaraan &L, adrKendaraan &p, adrKendaraan prec);
void deleteFirstServis(ListServis &L, adrServis &p);
void deleteLastServis(ListServis &L, adrServis &p);
void deleteAfterServis(ListServis &L, adrServis &p, adrServis prec);

void deleteServisByKendaraan(ListServis &L, string platNomor);
// Bimbang

adrKendaraan findKendaraanByPlatNomor(ListKendaraan L, string platNomor);
adrMekanik findMekanikBySpesialisasi(ListMekanik L, string spesialisasi);
adrMekanik findMekanikById(ListMekanik L, string id);
adrServis findServisByIdWO(ListServis L, int key);
adrServis lastServisByKendaraan(ListServis LS, string platNomor);
adrServis lastServisSelesaiByKendaraan(ListServis LS, string platNomor);


//counting functions

int countMekanik(ListMekanik L);
int countKendaraan(ListKendaraan L);
int countServis(ListServis L);

int hitungBanyakServisByMekanik(ListServis LS, string idMekanik);

int hitungBanyakServisByKendaraan(ListServis LS, string platNomor);

int hitungBanyakServisByJenis(ListServis LS, string jenisServis);



int countServisByStatus(ListServis LS, string status);
int countServisByBulan(ListServis LS, int bulan);

long long hitungTotalBiaya(adrServis p);

// util buat tanggal servis
string stringBulanServis(adrServis p);
int intBulanServis(adrServis p);


#endif // MLL_H_INCLUDED
