#include <iostream>

#include "bengkel.h"
using namespace std;

int main()
{
    ListKendaraan LK;
    ListMekanik LM;
    ListServis LS;
    createListBengkel(LM, LK, LS);
    
    pilihMenu();
    cout << "END" << endl;
    return 0;
}
