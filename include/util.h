#ifndef UTIL_H_INCLUDED
#define UTIL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// colors
const string BLUE   = "\033[34m";
const string RED    = "\033[31m";
const string GREEN  = "\033[32m";
const string RESET  = "\033[0m";

// YYYY-MM-DD
int getTahun(string tanggalServis);
int getBulan(string tanggalServis);
int getHari(string tanggalServis);
int daysInMonth(int year, int month);


string convertBulan(int bulan);
string convertStrToUpper(string str);
bool isValidTanggal(string tanggalServis);

#endif // UTIL_H_INCLUDED