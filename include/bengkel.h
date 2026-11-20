#ifndef BENGKEL_H_INCLUDED
#define BENGKEL_H_INCLUDED
#include "mll.h"
#include "bst.h"
#include <iostream>
using namespace std;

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
