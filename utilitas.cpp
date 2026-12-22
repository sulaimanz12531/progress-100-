#include "utilitas.h"
#include <cctype>
#include <cstdlib>

string bacaString(string pesan) {
    string s;
    while (true) {
        cout << pesan;
        if (!getline(cin, s)) {
            cout << endl << "Input berakhir. Program dihentikan." << endl;
            exit(0);
        }
        size_t awal = s.find_first_not_of(" \t");
        size_t akhir = s.find_last_not_of(" \t");
        if (awal != string::npos) return s.substr(awal, akhir - awal + 1);
        cout << "Input tidak boleh kosong." << endl;
    }
}

int bacaInt(string pesan, int minimal) {
    while (true) {
        string s = bacaString(pesan);
        try {
            size_t pos;
            int n = stoi(s, &pos);
            if (pos == s.size() && n >= minimal) return n;
        } catch (...) {
        }
        cout << "Input harus berupa angka bulat minimal " << minimal << "." << endl;
    }
}

string kecil(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = tolower((unsigned char)s[i]);
    return s;
}

bool sama(string a, string b) {
    return kecil(a) == kecil(b);
}
