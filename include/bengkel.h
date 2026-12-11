#ifndef BENGKEL_H_INCLUDED
#define BENGKEL_H_INCLUDED

#include <iostream>
#include "mll.h"
#include "bst.h"
#include "util.h"
using namespace std;

string formatAngka(long long nilai);
string rupiah(long long nilai);
bool parseNumber(string &input, int &number);
bool readNumber(int &number);
bool readDate(string &date);
bool isValidServiceType(string &type);

// Inisialisasi & Dummy Data
void createListBengkel(ListMekanik &LM, ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO);
/* IS: LM, LK, LS, dan treeWO sembarang
   FS: Semua list dan BST terinisialisasi kosong */

void clearBengkel(ListMekanik &LM, ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO);

void dummy(ListMekanik &LM, ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO);
/* IS: LM, LK, LS, treeWO kosong
   FS: Terisi data awal mekanik, kendaraan, dan beberapa work order */

// Menus
void printMenu();
void pilihMenu(ListMekanik &LM, ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO);
void printSubMenu(int menu);
void pilihSubMenu(int menu, ListMekanik &LM, ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO);

// Helper & Transaksi Servis (Sinkron MLL + BST)
int generateNextIdWO(ListServis LS);
adrMekanik findMekanikTerbaik(ListMekanik LM, ListServis LS, string spesialisasi);
Servis inputServis(int idWO);
void orderServis(ListServis &LS, ListKendaraan &LK, ListMekanik LM, BSTWorkOrder &treeWO, string platnomor);
void checkServis(BSTWorkOrder treeWO, ListServis LS);
void completeServis(ListServis &LS, BSTWorkOrder treeWO);

// Tampilan & Laporan
void tampilRiwayatServis(ListServis LS, ListKendaraan LK);
void tampilDaftarKendaraan(ListKendaraan LK, ListServis LS);
void tampilDaftarMekanik(ListMekanik LM, ListServis LS);
void tampilSemuaServis(ListServis LS);
void printStatistik(ListMekanik LM, ListKendaraan LK, ListServis LS);
void printStatistikBulanan(ListServis LS);
void reminderServis(ListKendaraan LK, ListServis LS);
void printInfoBST(BSTWorkOrder treeWO);

// Manajemen / Edit & Hapus Data (Sinkron MLL + BST)
void tambahKendaraanBaru(ListKendaraan &LK);
void tambahMekanikBaru(ListMekanik &LM);
void editKendaraan(ListKendaraan &LK);
void editMekanik(ListMekanik &LM);
void editServis(ListServis &LS, ListMekanik LM, BSTWorkOrder treeWO);
void hapusServisByIdWO(ListServis &LS, BSTWorkOrder &treeWO, int idWO);
void hapusKendaraanByPlat(ListKendaraan &LK, ListServis &LS, BSTWorkOrder &treeWO, string platNomor);
void hapusMekanikById(ListMekanik &LM, ListServis &LS, BSTWorkOrder &treeWO, string idMekanik);


//
adrServis lastServisByKendaraan(ListServis LS, string platNomor);
int countServisByStatus(ListServis LS, string status);

int countServisByBulan(ListServis LS, int bulan);

#endif // BENGKEL_H_INCLUDED