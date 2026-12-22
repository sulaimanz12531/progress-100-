#include "relasi.h"

adrRelasi newElmRelasi(int jumlah, string satuan, adrBahan child) {
    adrRelasi p = new ElmRelasi;
    p->jumlah = jumlah;
    p->satuan = satuan;
    p->child = child;
    p->next = NULL;
    return p;
}

adrRelasi findRelasi(adrResep R, string idBahan) {
    adrRelasi q = R->firstRelasi;
    while (q != NULL) {
        if (sama(q->child->info.idBahan, idBahan)) return q;
        q = q->next;
    }
    return NULL;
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

void findRelasiResepBahan(ListResep LR, string namaResep, string idBahan) {
    adrResep R = findResep(LR, namaResep);
    if (R == NULL) { cout << "Resep tidak ditemukan." << endl; return; }
    adrRelasi q = findRelasi(R, idBahan);
    if (q == NULL) { cout << "Relasi tidak ditemukan." << endl; return; }
    cout << "Relasi ditemukan: " << R->info.nama << " -> "
         << q->child->info.namaBahan << " (" << q->child->info.idBahan << "), "
         << q->jumlah << " " << q->satuan << endl;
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
