#include "parent.h"
#include "child.h"
#include "relasi.h"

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
