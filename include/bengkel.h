#ifndef BENGKEL_H_INCLUDED
#define BENGKEL_H_INCLUDED
#include "mll.h"
#include "bst.h"
#include "util.h"
#include <iostream>
using namespace std;

// Menus
void printMenu(int bentuk);
// Print Seluruh Menu
void pilihMenu(int bentuk);
// Pilih menu dengan menginput angka/nomor menu (option)
void printSubMenu(int menu);
// Print SubMenu berdasarkan menu yang dipilih
void pilihSubMenu(int menu);


void createListBengkel(ListMekanik &LM, ListKendaraan &LK, ListServis &LS);
/*  IS: ...
    FS: ...
*/

void orderServis(ListServis &LS, ListKendaraan LK, ListMekanik LM, string platnomor);

void completeServis();
// Complete servis yang sedang dalam status "PROSES" menjadi "SELESAI"
/*
    IS: ...
    FS: ...
*/

void dummy(ListMekanik &LM, ListKendaraan &LK);

void reminderServis(ListKendaraan LK, ListServis LS);
/*  IS: ...
    FS: ...
*/

#endif // BENGKEL_H_INCLUDED
