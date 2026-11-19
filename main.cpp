#include <iostream>

#include "bengkel.h"
using namespace std;

int main()
{
    ListKendaraan LK;
    ListMekanik LM;
    ListServis LS;
    createListBengkel(LM, LK, LS);
    dummy(LM, LK);
    orderServis(LS, LK, LM, "B1234XYZ");
    cout << "END" << endl;
    return 0;
}
