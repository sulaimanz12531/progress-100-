#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
using namespace std;

struct Resep {
    string nama;
    string kategori;
    int waktuMasak;
};

struct Bahan {
    string idBahan;
    string namaBahan;
    int harga;
};

typedef struct ElmResep *adrResep;
typedef struct ElmBahan *adrBahan;
typedef struct ElmRelasi *adrRelasi;

struct ElmBahan {
    Bahan info;
    adrBahan next;
};

struct ElmRelasi {
    int jumlah;
    string satuan;
    adrBahan child;
    adrRelasi next;
};

struct ElmResep {
    Resep info;
    adrRelasi firstRelasi;
    adrResep next;
};

struct ListResep { adrResep first; };
struct ListBahan { adrBahan first; };

string bacaString(string pesan);
int bacaInt(string pesan, int minimal);
string kecil(string s);
bool sama(string a, string b);
void tampilMenu();

void createListResep(ListResep &LR);
void createListBahan(ListBahan &LB);
adrResep newElmResep(Resep x);
adrBahan newElmBahan(Bahan x);
adrRelasi newElmRelasi(int jumlah, string satuan, adrBahan child);

void insertResep(ListResep &LR, Resep x);
void insertBahan(ListBahan &LB, Bahan x);
void insertRelasi(ListResep &LR, ListBahan &LB, string namaResep,
                  string idBahan, int jumlah, string satuan);
void deleteResep(ListResep &LR, string namaResep);
void deleteBahan(ListResep &LR, ListBahan &LB, string idBahan);
void deleteRelasi(ListResep &LR, string namaResep, string idBahan);
adrResep findResep(ListResep LR, string nama);
adrBahan findBahan(ListBahan LB, string idBahan);
adrRelasi findRelasi(adrResep R, string idBahan);

void findRelasiResepBahan(ListResep LR, string namaResep, string idBahan);
void tampilResep(ListResep LR);
void tampilBahan(ListBahan LB);
void tampilBahanDariResep(ListResep LR, string namaResep);
void tampilRelasi(ListResep LR);
void tampilBahanBesertaResep(ListResep LR, ListBahan LB);
void tampilResepDariBahan(ListResep LR, ListBahan LB, string idBahan);

void hitungRelasiTiapResep(ListResep LR);
void hitungRelasiBahan(ListResep LR, ListBahan LB, string idBahan);
void hitungBahanTanpaRelasi(ListResep LR, ListBahan LB);
void editRelasi(ListResep &LR, ListBahan &LB, string namaResep, string idLama,
                string idBaru, int jumlah, string satuan);

int main() {
    ListResep LR;
    ListBahan LB;
    createListResep(LR);
    createListBahan(LB);

    int pilihan;
    do {
        tampilMenu();
        pilihan = bacaInt("Pilihan: ", 0);

        string nama, id, satuan;
        int jumlah;

        switch (pilihan) {
        case 1: {
            Resep r;
            r.nama = bacaString("Nama resep : ");
            r.kategori = bacaString("Kategori   : ");
            r.waktuMasak = bacaInt("Waktu (mnt): ", 1);
            insertResep(LR, r);
            break;
        }
        case 2: {
            Bahan b;
            b.idBahan = bacaString("ID bahan   : ");
            b.namaBahan = bacaString("Nama bahan : ");
            b.harga = bacaInt("Harga (Rp) : ", 1);
            insertBahan(LB, b);
            break;
        }
        case 3:
            nama = bacaString("Nama resep : ");
            id = bacaString("ID bahan   : ");
            jumlah = bacaInt("Jumlah     : ", 1);
            satuan = bacaString("Satuan     : ");
            insertRelasi(LR, LB, nama, id, jumlah, satuan);
            break;
        case 4:
            nama = bacaString("Nama resep : ");
            deleteResep(LR, nama);
            break;
        case 5:
            id = bacaString("ID bahan   : ");
            deleteBahan(LR, LB, id);
            break;
        case 6:
            nama = bacaString("Nama resep : ");
            id = bacaString("ID bahan   : ");
            deleteRelasi(LR, nama, id);
            break;
        case 7: {
            nama = bacaString("Nama resep : ");
            adrResep p = findResep(LR, nama);
            if (p == NULL) cout << "Resep tidak ditemukan." << endl;
            else cout << "Ditemukan: " << p->info.nama << " | " << p->info.kategori
                      << " | " << p->info.waktuMasak << " menit" << endl;
            break;
        }
        case 8: {
            id = bacaString("ID bahan   : ");
            adrBahan p = findBahan(LB, id);
            if (p == NULL) cout << "Bahan tidak ditemukan." << endl;
            else cout << "Ditemukan: " << p->info.idBahan << " | " << p->info.namaBahan
                      << " | Rp" << p->info.harga << endl;
            break;
        }
        case 9:
            nama = bacaString("Nama resep : ");
            id = bacaString("ID bahan   : ");
            findRelasiResepBahan(LR, nama, id);
            break;
        case 10: tampilResep(LR); break;
        case 11: tampilBahan(LB); break;
        case 12:
            nama = bacaString("Nama resep : ");
            tampilBahanDariResep(LR, nama);
            break;
        case 13: tampilRelasi(LR); break;
        case 14: tampilBahanBesertaResep(LR, LB); break;
        case 15:
            id = bacaString("ID bahan   : ");
            tampilResepDariBahan(LR, LB, id);
            break;
        case 16: hitungRelasiTiapResep(LR); break;
        case 17:
            id = bacaString("ID bahan   : ");
            hitungRelasiBahan(LR, LB, id);
            break;
        case 18: hitungBahanTanpaRelasi(LR, LB); break;
        case 19: {
            string idBaru;
            nama = bacaString("Nama resep         : ");
            id = bacaString("ID bahan lama      : ");
            idBaru = bacaString("ID bahan baru      : ");
            jumlah = bacaInt("Jumlah baru        : ", 1);
            satuan = bacaString("Satuan baru        : ");
            editRelasi(LR, LB, nama, id, idBaru, jumlah, satuan);
            break;
        }
        case 0:
            cout << "Selesai." << endl;
            break;
        default:
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 0);

    return 0;
}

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

void tampilMenu() {
    cout << "\n===== SISTEM PENGELOLAAN RESEP & BAHAN =====" << endl;
    cout << " 1. Insert resep" << endl;
    cout << " 2. Insert bahan" << endl;
    cout << " 3. Insert relasi" << endl;
    cout << " 4. Delete resep" << endl;
    cout << " 5. Delete bahan" << endl;
    cout << " 6. Delete relasi" << endl;
    cout << " 7. Find resep" << endl;
    cout << " 8. Find bahan" << endl;
    cout << " 9. Find relasi" << endl;
    cout << "10. Show semua resep" << endl;
    cout << "11. Show semua bahan" << endl;
    cout << "12. Show bahan dari resep tertentu" << endl;
    cout << "13. Show setiap resep beserta bahannya" << endl;
    cout << "14. Show setiap bahan beserta resepnya" << endl;
    cout << "15. Show resep yang memakai bahan tertentu" << endl;
    cout << "16. Count relasi dari setiap resep" << endl;
    cout << "17. Count relasi yang dimiliki bahan tertentu" << endl;
    cout << "18. Count bahan yang tidak memiliki relasi" << endl;
    cout << "19. Edit relasi (ganti bahan pada resep)" << endl;
    cout << " 0. Keluar" << endl;
}

void createListResep(ListResep &LR) { LR.first = NULL; }
void createListBahan(ListBahan &LB) { LB.first = NULL; }

adrResep newElmResep(Resep x) {
    adrResep p = new ElmResep;
    p->info = x;
    p->firstRelasi = NULL;
    p->next = NULL;
    return p;
}

adrBahan newElmBahan(Bahan x) {
    adrBahan p = new ElmBahan;
    p->info = x;
    p->next = NULL;
    return p;
}

adrRelasi newElmRelasi(int jumlah, string satuan, adrBahan child) {
    adrRelasi p = new ElmRelasi;
    p->jumlah = jumlah;
    p->satuan = satuan;
    p->child = child;
    p->next = NULL;
    return p;
}

adrResep findResep(ListResep LR, string nama) {
    adrResep p = LR.first;
    while (p != NULL) {
        if (sama(p->info.nama, nama)) return p;
        p = p->next;
    }
    return NULL;
}

adrBahan findBahan(ListBahan LB, string idBahan) {
    adrBahan p = LB.first;
    while (p != NULL) {
        if (sama(p->info.idBahan, idBahan)) return p;
        p = p->next;
    }
    return NULL;
}

adrRelasi findRelasi(adrResep R, string idBahan) {
    adrRelasi q = R->firstRelasi;
    while (q != NULL) {
        if (sama(q->child->info.idBahan, idBahan)) return q;
        q = q->next;
    }
    return NULL;
}

void insertResep(ListResep &LR, Resep x) {
    if (findResep(LR, x.nama) != NULL) {
        cout << "Resep \"" << x.nama << "\" sudah ada (nama harus unik)." << endl;
        return;
    }
    adrResep p = newElmResep(x);
    if (LR.first == NULL) {
        LR.first = p;
    } else {
        adrResep q = LR.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
    cout << "Resep \"" << x.nama << "\" berhasil ditambahkan." << endl;
}

void insertBahan(ListBahan &LB, Bahan x) {
    if (findBahan(LB, x.idBahan) != NULL) {
        cout << "Bahan dengan ID " << x.idBahan << " sudah ada (ID harus unik)." << endl;
        return;
    }
    adrBahan p = newElmBahan(x);
    if (LB.first == NULL) {
        LB.first = p;
    } else {
        adrBahan q = LB.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
    cout << "Bahan " << x.idBahan << " (" << x.namaBahan << ") berhasil ditambahkan." << endl;
}

void insertRelasi(ListResep &LR, ListBahan &LB, string namaResep,
                  string idBahan, int jumlah, string satuan) {
    adrResep R = findResep(LR, namaResep);
    if (R == NULL) { cout << "Resep tidak ditemukan." << endl; return; }

    adrBahan B = findBahan(LB, idBahan);
    if (B == NULL) { cout << "Bahan tidak ditemukan." << endl; return; }

    if (findRelasi(R, idBahan) != NULL) { cout << "Relasi sudah ada." << endl; return; }
    if (jumlah <= 0) { cout << "Jumlah harus lebih dari 0." << endl; return; }

    adrRelasi p = newElmRelasi(jumlah, satuan, B);
    if (R->firstRelasi == NULL) {
        R->firstRelasi = p;
    } else {
        adrRelasi q = R->firstRelasi;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
    cout << "Relasi berhasil ditambahkan." << endl;
}

void deleteRelasi(ListResep &LR, string namaResep, string idBahan) {
    adrResep R = findResep(LR, namaResep);
    if (R == NULL) { cout << "Resep tidak ditemukan." << endl; return; }

    adrRelasi q = R->firstRelasi, prec = NULL;
    while (q != NULL && !sama(q->child->info.idBahan, idBahan)) {
        prec = q;
        q = q->next;
    }
    if (q == NULL) { cout << "Relasi tidak ditemukan." << endl; return; }

    if (prec == NULL) R->firstRelasi = q->next;
    else prec->next = q->next;
    delete q;
    cout << "Relasi berhasil dihapus." << endl;
}

void deleteResep(ListResep &LR, string namaResep) {
    adrResep p = LR.first, prec = NULL;
    while (p != NULL && !sama(p->info.nama, namaResep)) {
        prec = p;
        p = p->next;
    }
    if (p == NULL) { cout << "Resep tidak ditemukan." << endl; return; }

    while (p->firstRelasi != NULL) {
        adrRelasi q = p->firstRelasi;
        p->firstRelasi = q->next;
        delete q;
    }

    if (prec == NULL) LR.first = p->next;
    else prec->next = p->next;
    delete p;
    cout << "Resep berhasil dihapus beserta relasinya." << endl;
}

void deleteBahan(ListResep &LR, ListBahan &LB, string idBahan) {
    adrBahan b = LB.first, precB = NULL;
    while (b != NULL && !sama(b->info.idBahan, idBahan)) {
        precB = b;
        b = b->next;
    }
    if (b == NULL) { cout << "Bahan tidak ditemukan." << endl; return; }

    adrResep R = LR.first;
    while (R != NULL) {
        adrRelasi q = R->firstRelasi, prec = NULL;
        while (q != NULL && q->child != b) {
            prec = q;
            q = q->next;
        }
        if (q != NULL) {
            if (prec == NULL) R->firstRelasi = q->next;
            else prec->next = q->next;
            delete q;
        }
        R = R->next;
    }

    if (precB == NULL) LB.first = b->next;
    else precB->next = b->next;
    delete b;
    cout << "Bahan berhasil dihapus beserta semua relasinya." << endl;
}

void findRelasiResepBahan(ListResep LR, string namaResep, string idBahan) {
    adrResep R = findResep(LR, namaResep);
    if (R == NULL) { cout << "Resep tidak ditemukan." << endl; return; }
    adrRelasi q = findRelasi(R, idBahan);
    if (q == NULL) { cout << "Relasi tidak ditemukan." << endl; return; }
    cout << "Relasi ditemukan: " << R->info.nama << " -> "
         << q->child->info.namaBahan << " (" << q->child->info.idBahan << "), "
         << q->jumlah << " " << q->satuan << endl;
}

void tampilResep(ListResep LR) {
    if (LR.first == NULL) { cout << "List resep kosong." << endl; return; }
    adrResep p = LR.first;
    int no = 1;
    while (p != NULL) {
        cout << no++ << ". " << p->info.nama << " | " << p->info.kategori
             << " | " << p->info.waktuMasak << " menit" << endl;
        p = p->next;
    }
}

void tampilBahan(ListBahan LB) {
    if (LB.first == NULL) { cout << "List bahan kosong." << endl; return; }
    adrBahan p = LB.first;
    while (p != NULL) {
        cout << p->info.idBahan << " | " << p->info.namaBahan
             << " | Rp" << p->info.harga << endl;
        p = p->next;
    }
}

void tampilBahanDariResep(ListResep LR, string namaResep) {
    adrResep R = findResep(LR, namaResep);
    if (R == NULL) { cout << "Resep tidak ditemukan." << endl; return; }
    cout << "Bahan untuk " << R->info.nama << ":" << endl;
    if (R->firstRelasi == NULL) { cout << "   (belum memiliki bahan)" << endl; return; }
    adrRelasi q = R->firstRelasi;
    while (q != NULL) {
        cout << "   - " << q->child->info.idBahan << " | " << q->child->info.namaBahan
             << " | Rp" << q->child->info.harga << " | " << q->jumlah << " "
             << q->satuan << endl;
        q = q->next;
    }
}

void tampilRelasi(ListResep LR) {
    if (LR.first == NULL) { cout << "List resep kosong." << endl; return; }
    adrResep p = LR.first;
    while (p != NULL) {
        cout << p->info.nama << " (" << p->info.kategori << ", "
             << p->info.waktuMasak << " menit):" << endl;
        if (p->firstRelasi == NULL) {
            cout << "   (belum memiliki bahan)" << endl;
        } else {
            adrRelasi q = p->firstRelasi;
            while (q != NULL) {
                cout << "   - " << q->child->info.namaBahan << " ("
                     << q->child->info.idBahan << "): " << q->jumlah << " "
                     << q->satuan << endl;
                q = q->next;
            }
        }
        p = p->next;
    }
}

void tampilBahanBesertaResep(ListResep LR, ListBahan LB) {
    if (LB.first == NULL) { cout << "List bahan kosong." << endl; return; }
    adrBahan b = LB.first;
    while (b != NULL) {
        cout << b->info.idBahan << " | " << b->info.namaBahan << " | Rp"
             << b->info.harga << endl;
        bool ada = false;
        adrResep R = LR.first;
        while (R != NULL) {
            adrRelasi q = R->firstRelasi;
            while (q != NULL) {
                if (q->child == b) {
                    cout << "   - dipakai di " << R->info.nama << " ("
                         << R->info.kategori << ", " << R->info.waktuMasak
                         << " menit): " << q->jumlah << " " << q->satuan << endl;
                    ada = true;
                }
                q = q->next;
            }
            R = R->next;
        }
        if (!ada) cout << "   (belum dipakai di resep mana pun)" << endl;
        b = b->next;
    }
}

void tampilResepDariBahan(ListResep LR, ListBahan LB, string idBahan) {
    adrBahan b = findBahan(LB, idBahan);
    if (b == NULL) { cout << "Bahan tidak ditemukan." << endl; return; }
    cout << "Resep yang memakai " << b->info.namaBahan << ":" << endl;
    bool ada = false;
    adrResep R = LR.first;
    while (R != NULL) {
        adrRelasi q = findRelasi(R, b->info.idBahan);
        if (q != NULL) {
            cout << "   - " << R->info.nama << " | " << R->info.kategori << " | "
                 << R->info.waktuMasak << " menit | " << q->jumlah << " "
                 << q->satuan << endl;
            ada = true;
        }
        R = R->next;
    }
    if (!ada) cout << "   (tidak ada)" << endl;
}

void hitungRelasiTiapResep(ListResep LR) {
    if (LR.first == NULL) { cout << "List resep kosong." << endl; return; }
    adrResep p = LR.first;
    while (p != NULL) {
        int jumlah = 0;
        adrRelasi q = p->firstRelasi;
        while (q != NULL) {
            jumlah++;
            q = q->next;
        }
        cout << p->info.nama << " : " << jumlah << " relasi (bahan)" << endl;
        p = p->next;
    }
}

void hitungRelasiBahan(ListResep LR, ListBahan LB, string idBahan) {
    adrBahan b = findBahan(LB, idBahan);
    if (b == NULL) { cout << "Bahan tidak ditemukan." << endl; return; }
    int jumlah = 0;
    adrResep R = LR.first;
    while (R != NULL) {
        if (findRelasi(R, b->info.idBahan) != NULL) jumlah++;
        R = R->next;
    }
    cout << "Bahan " << b->info.namaBahan << " (" << b->info.idBahan << ") dipakai di "
         << jumlah << " resep." << endl;
}

void hitungBahanTanpaRelasi(ListResep LR, ListBahan LB) {
    int jumlah = 0;
    adrBahan b = LB.first;
    while (b != NULL) {
        bool dipakai = false;
        adrResep R = LR.first;
        while (R != NULL && !dipakai) {
            if (findRelasi(R, b->info.idBahan) != NULL) dipakai = true;
            R = R->next;
        }
        if (!dipakai) {
            cout << "   - " << b->info.idBahan << " | " << b->info.namaBahan << endl;
            jumlah++;
        }
        b = b->next;
    }
    cout << "Jumlah bahan tanpa relasi: " << jumlah << endl;
}

void editRelasi(ListResep &LR, ListBahan &LB, string namaResep, string idLama,
                string idBaru, int jumlah, string satuan) {
    adrResep R = findResep(LR, namaResep);
    if (R == NULL) { cout << "Resep tidak ditemukan." << endl; return; }

    adrRelasi q = findRelasi(R, idLama);
    if (q == NULL) { cout << "Relasi dengan bahan lama tidak ditemukan." << endl; return; }

    adrBahan baru = findBahan(LB, idBaru);
    if (baru == NULL) { cout << "Bahan baru tidak ditemukan." << endl; return; }

    adrRelasi cek = findRelasi(R, idBaru);
    if (cek != NULL && cek != q) {
        cout << "Resep ini sudah memakai bahan tersebut." << endl;
        return;
    }
    if (jumlah <= 0) { cout << "Jumlah harus lebih dari 0." << endl; return; }

    q->child = baru;
    q->jumlah = jumlah;
    q->satuan = satuan;
    cout << "Relasi berhasil diubah: " << R->info.nama << " -> " << baru->info.namaBahan
         << " (" << jumlah << " " << satuan << ")" << endl;
}
