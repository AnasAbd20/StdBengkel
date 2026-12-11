#include <iostream>
#include "bengkel.h"
using namespace std;

int main(){
    ListKendaraan LK;
    ListMekanik LM;
    ListServis LS;
    BSTWorkOrder treeWO;

    createListBengkel(LM, LK, LS, treeWO);
    dummy(LM, LK, LS, treeWO);

    pilihMenu(LM, LK, LS, treeWO);
    clearBengkel(LM, LK, LS, treeWO);
    cout << "END" << endl;
    return 0;
}
