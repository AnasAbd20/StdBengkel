#include "util.h"


int getTahun(string tanggalServis){
    if (tanggalServis.length() < 10){
        return 0;
    }
    return (tanggalServis[0]-'0') * 1000 + (tanggalServis[1]-'0') * 100 + (tanggalServis[2]-'0') * 10 + (tanggalServis[3]-'0');
}

int getBulan(string tanggalServis){
    if (tanggalServis.length() < 10){
        return 0;
    }
    return (tanggalServis[5]-'0') * 10 + (tanggalServis[6]-'0');
}

int getHari(string tanggalServis){
    if (tanggalServis.length() < 10){
        return 0;
    }
    return (tanggalServis[8]-'0') * 10 + (tanggalServis[9]-'0');
}

int daysInMonth(int year, int month){
    if (month < 1 || month > 12){
        return 0;
    }
    if (month == 2){
        if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0)){
            return 29;
        }
        return 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11){
        return 30;
    }
    return 31;
}

string convertBulan(int bulan){
    switch(bulan){
        case 1: return "JANUARI";
        case 2: return "FEBRUARI";
        case 3: return "MARET";
        case 4: return "APRIL";
        case 5: return "MEI";
        case 6: return "JUNI";
        case 7: return "JULI";
        case 8: return "AGUSTUS";
        case 9: return "SEPTEMBER";
        case 10: return "OKTOBER";
        case 11: return "NOVEMBER";
        case 12: return "DESEMBER";
        default: return "-"; // return "-" if the month is invalid
    }
}

string convertStrToUpper(string str){
    for(size_t i = 0; i < str.length(); i++){
        str[i] = toupper(str[i]);
    }
    return str;
}

bool isValidTanggal(string tanggalServis){
    if (tanggalServis.length() != 10){
        return false;
    }
    if (tanggalServis[4] != '-' || tanggalServis[7] != '-'){
        return false;
    }
    bool validDigits = true;
    for (int i = 0; i < 10 && validDigits; i++){
        if (i != 4 && i != 7){
            validDigits = tanggalServis[i] >= '0' && tanggalServis[i] <= '9';
        }
    }
    if (!validDigits){
        return false;
    }
    int tahun = getTahun(tanggalServis);
    int bulan = getBulan(tanggalServis);
    int hari  = getHari(tanggalServis);
    return tahun >= 1900 && hari >= 1 && hari <= daysInMonth(tahun, bulan);
}
