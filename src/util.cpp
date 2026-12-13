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
string formatAngka(long long nilai){
    string angka = to_string(nilai);
    for (int i = (int) angka.length() - 3; i > 0; i -= 3){
        angka.insert(i, ".");
    }
    return angka;
}

string rupiah(long long nilai){
    return "RP " + formatAngka(nilai);
}

bool parseNumber(const string &input, int &number){
    int result = 0;
    bool valid = !input.empty();
    for (size_t i = 0; i < input.length() && valid; i++){
        int digit = input[i] - '0';
        if (digit < 0 || digit > 9 || result > (BATAS_ANGKA - digit) / 10){
            valid = false;
        } else {
            result = result * 10 + digit;
        }
    }
    if (valid){
        number = result;
    }
    return valid;
}

bool readNumber(int &number){
    string input;
    if (!(cin >> input)){
        return false;
    }
    if (!parseNumber(input, number)){
        cout << RED << "INPUT TIDAK VALID! MASUKKAN ANGKA BULAT NONNEGATIF." << RESET << endl;
        cin.ignore(1000, '\n');
        return false;
    }
    return true;
}

bool readDate(string &date){
    cin >> date;
    while (cin && !isValidTanggal(date)){
        cout << RED << "TANGGAL TIDAK VALID! GUNAKAN YYYY-MM-DD: " << RESET;
        cin >> date;
    }
    return !cin.fail();
}

bool isValidServiceType(const string &type){
    return type == "MESIN" || type == "BODY" || type == "KELISTRIKAN";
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
        if (str[i] >= 'a' && str[i] <= 'z'){
            str[i] = str[i] - 'a' + 'A';
        }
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

// ================= TABEL SEDERHANA (ARRAY STATIS) =================

void cetakGarisTabel(const int lebar[], int jumlah){
    cout << "+";
    for (int i = 0; i < jumlah; i++){
        cout << string(lebar[i] + 2, '-') << "+";
    }
    cout << endl;
}

void cetakBarisTabel(const string isi[], const int lebar[], const bool rataKanan[], int jumlah){
    cout << "|";
    for (int i = 0; i < jumlah; i++){
        string teks = convertStrToUpper(isi[i]);
        int spasi = lebar[i] - (int) teks.length();
        if (spasi < 0){
            spasi = 0;
        }
        cout << " ";
        if (rataKanan[i]){
            cout << string(spasi, ' ') << teks;
        } else {
            cout << teks << string(spasi, ' ');
        }
        cout << " |";
    }
    cout << endl;
}

void cetakTabel(const string header[], const BarisTabel baris[], int jumlahBaris, int jumlahKolom, const bool rataKanan[]){
    if (jumlahKolom <= 0 || jumlahKolom > KOLOM_MAKS){
        return;
    }

    int lebar[KOLOM_MAKS];
    for (int c = 0; c < jumlahKolom; c++){
        lebar[c] = (int) header[c].length();
    }
    for (int r = 0; r < jumlahBaris; r++){
        for (int c = 0; c < jumlahKolom; c++){
            int panjang = (int) baris[r].sel[c].length();
            if (panjang > lebar[c]){
                lebar[c] = panjang;
            }
        }
    }

    bool rataKiri[KOLOM_MAKS];
    string barisHeader[KOLOM_MAKS];
    for (int c = 0; c < KOLOM_MAKS; c++){
        rataKiri[c] = false;
        if (c < jumlahKolom){
            barisHeader[c] = header[c];
        }
    }

    cetakGarisTabel(lebar, jumlahKolom);
    cetakBarisTabel(barisHeader, lebar, rataKiri, jumlahKolom);
    cetakGarisTabel(lebar, jumlahKolom);
    for (int r = 0; r < jumlahBaris; r++){
        cetakBarisTabel(baris[r].sel, lebar, rataKanan, jumlahKolom);
    }
    cetakGarisTabel(lebar, jumlahKolom);
}

void cetakDetailTabel(const string label[], const string nilai[], int jumlah){
    int lebarLabel = 5;
    int lebarNilai = 5;
    for (int i = 0; i < jumlah; i++){
        if ((int) label[i].length() > lebarLabel){
            lebarLabel = (int) label[i].length();
        }
        if ((int) nilai[i].length() > lebarNilai){
            lebarNilai = (int) nilai[i].length();
        }
    }

    int lebar[2] = {lebarLabel, lebarNilai};
    bool rataKanan[2] = {false, false};
    string header[2] = {"FIELD", "NILAI"};
    cetakGarisTabel(lebar, 2);
    cetakBarisTabel(header, lebar, rataKanan, 2);
    cetakGarisTabel(lebar, 2);
    for (int i = 0; i < jumlah; i++){
        string isi[2];
        isi[0] = label[i];
        isi[1] = nilai[i];
        cetakBarisTabel(isi, lebar, rataKanan, 2);
    }
    cetakGarisTabel(lebar, 2);
}
