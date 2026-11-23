#include "util.h"


int getTahun(string tanggalServis){
    return tanggalServis[0] * 1000 + tanggalServis[1] * 100 + tanggalServis[2] * 10 + tanggalServis[3];
}

int getBulan(string tanggalServis){
    return tanggalServis[5] * 10 + tanggalServis[6];
}

int getHari(string tanggalServis){
    return tanggalServis[8] * 10 + tanggalServis[9];
}

string convertBulan(int bulan){
    switch(bulan){
        case 1: return "Januari";
        case 2: return "Februari";
        case 3: return "Maret";
        case 4: return "April";
        case 5: return "Mei";
        case 6: return "Juni";
        case 7: return "Juli";
        case 8: return "Agustus";
        case 9: return "September";
        case 10: return "Oktober";
        case 11: return "November";
        case 12: return "Desember";
        default: return "-"; // return "-" if the month is invalid
    }
}



string convertStrToUpper(string str){
    for(int i = 0; i < str.length(); i++){
        str[i] = toupper(str[i]);
    }
    return str;
}