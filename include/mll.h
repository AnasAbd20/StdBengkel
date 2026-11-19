#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED
#include <iostream>
#include <string>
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
    adrMekanik mekanik; // relasi ke mekanik yang menangani servis (bisa lebih dari 1 per servis)
    adrKendaraan kendaraan; // relasi ke kendaraan yang diservis (hanya 1 kendaraan per servis)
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

void createListMekanik(ListMekanik &L);
/*  IS: ...
    FS: ...
*/
void createListKendaraan(ListKendaraan &L);
void createListServis(ListServis &L);
adrMekanik allocateMekanik(Mekanik x);
adrKendaraan allocateKendaraan(Kendaraan x);
adrServis allocateServis(Servis x, adrMekanik m, adrKendaraan k);

bool isEmptyMekanik(ListMekanik L);
bool isEmptyKendaraan(ListKendaraan L);
bool isEmptyServis(ListServis L);

int countMekanik(ListMekanik L);
int countKendaraan(ListKendaraan L);
int countServis(ListServis L);

void insertFirstMekanik(ListMekanik &L, adrMekanik p);

void insertLastKendaraan(ListKendaraan &L, adrKendaraan p);

void insertLastServis(ListServis &L, adrServis p);
void insertAfterServis(ListServis &L, adrServis p, adrServis prec);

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
/*  IS: ...
    FS: ...
*/

adrKendaraan findKendaraanByPlatNomor(ListKendaraan L, string platNomor);
adrMekanik findMekanikBySpesialisasi(ListMekanik L, string spesialisasi);
adrMekanik findMekanikById(ListMekanik L, string id);

adrServis lastServisByKendaraan(ListServis LS, string platNomor);

int hitungBanyakServisMekanik(ListServis LS, string idMekanik);

int getTahunServis(adrServis p);
int getBulanServis(adrServis p);
int getHariServis(adrServis p);

string convertBulan(int bulan);

string convertStrToUpper(string str);




#endif // MLL_H_INCLUDED
