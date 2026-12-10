#include "util.h"


int getTahun(string tanggalServis){
     
    return (tanggalServis[0]-'0') * 1000 + (tanggalServis[1]-'0') * 100 + (tanggalServis[2]-'0') * 10 + (tanggalServis[3]-'0');
}

int getBulan(string tanggalServis){
    return (tanggalServis[5]-'0') * 10 + (tanggalServis[6]-'0');
}

int getHari(string tanggalServis){
    return (tanggalServis[8]-'0') * 10 + (tanggalServis[9]-'0');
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
    for(int i = 0; i < str.length(); i++){
        str[i] = toupper(str[i]);
    }
    return str;
}