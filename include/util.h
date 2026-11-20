#ifndef UTIL_H_INCLUDED
#define UTIL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;


// YYYY-MM-DD
int getTahun(string tanggalServis);
int getBulan(string tanggalServis);
int getHari(string tanggalServis);

string convertBulan(int bulan);

string convertStrToUpper(string str);

#endif // UTIL_H_INCLUDED