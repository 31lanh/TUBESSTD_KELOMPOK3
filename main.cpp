#include "mll.h"
#include "bst.h"

string bacaTeks(string label) {
    string s;
    cout << label;
    cin >> s;
    return s;
}

int bacaInt(string label) {
    int x;
    cout << label;
    cin >> x;
    return x;
}

int bacaJam(string label) {
    int jam;
    int mnt;
    cout << label << endl;
    jam = bacaInt("  Jam   (0-23) : ");
    mnt = bacaInt("  Menit (0-59) : ");
    while (jam < 0 || jam > 23 || mnt < 0 || mnt > 59) {
        cout << "Jam/menit tidak valid, ulangi." << endl;
        jam = bacaInt("  Jam   (0-23) : ");
        mnt = bacaInt("  Menit (0-59) : ");
    }
    return jam * 60 + mnt;
}

InfoJadwal buatInfo(string kode, Penerbangan f) {
    InfoJadwal x;
    x.jam = f.jam;
    x.nomor = f.nomor;
    x.kodeMaskapai = kode;
    x.tujuan = f.tujuan;
    return x;
}

int tambahMaskapai(ListParent &L, string kode, string nama, string negara) {
    int status = 0;
    Maskapai m;
    if (findParent(L, kode) == nullptr) {
        m.kode = kode;
        m.nama = nama;
        m.negara = negara;
        insertParentLast(L, createParent(m));
        status = 1;
    }
    return status;
}

int tambahPenerbangan(ListParent &L, adrNode &root, string kode, string nomor,
                      string tujuan, int jam, int kapasitas) {
    int status;
    adrParent P = findParent(L, kode);
    adrParent pemilik;
    Penerbangan f;

    if (P == nullptr) {
        status = 0;
    } else if (findChildGlobal(L, nomor, pemilik) != nullptr) {
        status = -1;
    } else {
        f.nomor = nomor;
        f.tujuan = tujuan;
        f.jam = jam;
        f.kapasitas = kapasitas;
        insertChildFirst(P, createChild(f));
        insertNode(root, buatInfo(kode, f));
        status = 1;
    }
    return status;
}

void peringatanBentrok(adrNode root, int jam) {
    int n = countRange(root, jam - 29, jam + 29) - 1;
    if (n > 0) {
        cout << "PERINGATAN: ada " << n << " penerbangan lain yang berangkat kurang dari "
             << "30 menit dari jam " << formatJam(jam) << " (termasuk penerbangan ini di daftar):" << endl;
        tampilRange(root, jam - 29, jam + 29);
    }
}

void menuTambahMaskapai(ListParent &L) {
    string kode = bacaTeks("Kode maskapai : ");
    string nama = bacaTeks("Nama maskapai : ");
    string negara = bacaTeks("Negara        : ");
    if (tambahMaskapai(L, kode, nama, negara) == 1) {
        cout << "Maskapai berhasil ditambahkan." << endl;
    } else {
        cout << "Kode maskapai sudah dipakai." << endl;
    }
}

void menuTambahPenerbangan(ListParent &L, adrNode &root) {
    string kode = bacaTeks("Kode maskapai      : ");
    string nomor = bacaTeks("Nomor penerbangan  : ");
    string tujuan = bacaTeks("Tujuan             : ");
    int kapasitas = bacaInt("Kapasitas          : ");
    int jam = bacaJam("Jam keberangkatan:");
    int status = tambahPenerbangan(L, root, kode, nomor, tujuan, jam, kapasitas);

    if (status == 1) {
        cout << "Penerbangan berhasil ditambahkan (MLL + BST)." << endl;
        peringatanBentrok(root, jam);
    } else if (status == 0) {
        cout << "Maskapai tidak ditemukan." << endl;
    } else {
        cout << "Nomor penerbangan sudah terdaftar." << endl;
    }
}

void menuHapusMaskapai(ListParent &L, adrNode &root) {
    string kode = bacaTeks("Kode maskapai yang dihapus : ");
    adrParent P = findParent(L, kode);
    adrChild C;
    bool ok;

    if (P == nullptr) {
        cout << "Maskapai tidak ditemukan." << endl;
    } else {
        C = P->firstChild;
        while (C != nullptr) {
            deleteNode(root, buatInfo(kode, C->info));
            C = C->next;
        }
        deleteParent(L, kode, ok);
        cout << "Maskapai beserta seluruh penerbangannya dihapus (MLL + BST)." << endl;
    }
}

void menuBatalkan(ListParent &L, adrNode &root) {
    string nomor = bacaTeks("Nomor penerbangan yang dibatalkan : ");
    adrParent P;
    adrChild C = findChildGlobal(L, nomor, P);
    bool ok;

    if (C == nullptr) {
        cout << "Penerbangan tidak ditemukan." << endl;
    } else {
        deleteNode(root, buatInfo(P->info.kode, C->info));
        deleteChild(P, nomor, ok);
        cout << "Penerbangan " << nomor << " dibatalkan (dihapus dari MLL dan BST)." << endl;
    }
}

void menuPindahRelasi(ListParent &L, adrNode &root) {
    string nomor = bacaTeks("Nomor penerbangan          : ");
    string kodeBaru = bacaTeks("Kode maskapai tujuan baru  : ");
    adrParent asal;
    adrChild C = findChildGlobal(L, nomor, asal);
    adrParent baru = findParent(L, kodeBaru);

    if (C == nullptr) {
        cout << "Penerbangan tidak ditemukan." << endl;
    } else if (baru == nullptr) {
        cout << "Maskapai tujuan tidak ditemukan." << endl;
    } else if (baru == asal) {
        cout << "Penerbangan sudah milik maskapai tersebut." << endl;
    } else {
        deleteNode(root, buatInfo(asal->info.kode, C->info));
        deleteRelasi(asal, nomor, C);
        insertChildFirst(baru, C);
        insertNode(root, buatInfo(kodeBaru, C->info));
        cout << "Relasi lama diputus, relasi baru dibuat ke " << baru->info.nama << "." << endl;
    }
}

void menuCariMaskapai(ListParent &L) {
    string kode = bacaTeks("Kode maskapai : ");
    adrParent P = findParent(L, kode);
    adrChild C;

    if (P == nullptr) {
        cout << "Maskapai tidak ditemukan." << endl;
    } else {
        cout << "[" << P->info.kode << "] " << P->info.nama << " - " << P->info.negara << endl;
        C = P->firstChild;
        while (C != nullptr) {
            cout << "    - ";
            tampilChild(C);
            cout << endl;
            C = C->next;
        }
    }
}

void menuCariPenerbangan(ListParent &L) {
    string nomor = bacaTeks("Nomor penerbangan : ");
    adrParent P;
    adrChild C = findChildGlobal(L, nomor, P);

    if (C == nullptr) {
        cout << "Penerbangan tidak ditemukan." << endl;
    } else {
        tampilChild(C);
        cout << " | maskapai: " << P->info.nama << " (" << P->info.kode << ")" << endl;
    }
}

void menuCekRelasi(ListParent &L) {
    string kode = bacaTeks("Kode maskapai      : ");
    string nomor = bacaTeks("Nomor penerbangan  : ");
    if (isRelated(L, kode, nomor)) {
        cout << "YA, maskapai " << kode << " dan penerbangan " << nomor << " berelasi." << endl;
    } else {
        cout << "TIDAK berelasi." << endl;
    }
}

void menuJumlah(ListParent &L) {
    string kode = bacaTeks("Kode maskapai (jumlah penerbangannya) : ");
    string nomor = bacaTeks("Nomor penerbangan (jumlah maskapainya) : ");
    adrParent P = findParent(L, kode);

    if (P == nullptr) {
        cout << "Maskapai " << kode << " tidak ditemukan." << endl;
    } else {
        cout << "Jumlah penerbangan maskapai " << kode << " : " << countChild(P) << endl;
    }
    cout << "Jumlah maskapai untuk penerbangan " << nomor << " : "
         << countParentOfChild(L, nomor) << endl;
}

void menuCariJam(adrNode root) {
    int jam = bacaJam("Cari jam keberangkatan:");
    adrNode p = searchJam(root, jam);

    if (p == nullptr) {
        cout << "Tidak ada penerbangan pada jam " << formatJam(jam) << "." << endl;
    } else {
        cout << "Penerbangan pada jam " << formatJam(jam) << ":" << endl;
        tampilRange(root, jam, jam);
    }
}

void menuTraversal(adrNode root) {
    cout << "--- In-order ---" << endl;
    inOrder(root);
    cout << "--- Pre-order ---" << endl;
    preOrder(root);
    cout << "--- Post-order ---" << endl;
    postOrder(root);
}

void menuStatistikBST(adrNode root) {
    adrNode mn = findMin(root);
    adrNode mx = findMax(root);

    if (root == nullptr) {
        cout << "BST kosong." << endl;
    } else {
        cout << "Penerbangan paling awal  : ";
        tampilNode(mn);
        cout << "Penerbangan paling akhir : ";
        tampilNode(mx);
        cout << "Tinggi pohon             : " << tinggi(root) << endl;
        cout << "Jumlah node              : " << jumlahNode(root) << endl;
    }
}

void menuJadwalTerurut(adrNode root) {
    cout << "=== Jadwal keberangkatan (terurut jam) ===" << endl;
    if (root == nullptr) {
        cout << "(jadwal kosong)" << endl;
    } else {
        inOrder(root);
    }
}

void menuRentangJam(adrNode root) {
    int lo = bacaJam("Jam awal:");
    int hi = bacaJam("Jam akhir:");

    if (lo > hi) {
        cout << "Jam awal harus <= jam akhir." << endl;
    } else if (countRange(root, lo, hi) == 0) {
        cout << "Tidak ada penerbangan pada rentang tersebut." << endl;
    } else {
        cout << "Penerbangan " << formatJam(lo) << " - " << formatJam(hi) << ":" << endl;
        tampilRange(root, lo, hi);
    }
}

int hitungTujuan(ListParent L, string tujuan) {
    int n = 0;
    adrParent P = L.first;
    adrChild C;
    while (P != nullptr) {
        C = P->firstChild;
        while (C != nullptr) {
            if (C->info.tujuan == tujuan) {
                n++;
            }
            C = C->next;
        }
        P = P->next;
    }
    return n;
}

void menuMaskapaiTerbanyak(ListParent &L) {
    adrParent P = L.first;
    adrChild C;
    int maks = 0;
    int n;
    int nTujuan;
    int maksTujuan = 0;
    string tujuanTerbanyak = "";

    if (P == nullptr) {
        cout << "Belum ada maskapai." << endl;
    } else {
        while (P != nullptr) {
            n = countChild(P);
            if (n > maks) {
                maks = n;
            }
            P = P->next;
        }
        cout << "Maskapai dengan penerbangan terbanyak (" << maks << " penerbangan):" << endl;
        P = L.first;
        while (P != nullptr) {
            if (countChild(P) == maks) {
                cout << "  - [" << P->info.kode << "] " << P->info.nama << endl;
            }
            P = P->next;
        }
        P = L.first;
        while (P != nullptr) {
            C = P->firstChild;
            while (C != nullptr) {
                nTujuan = hitungTujuan(L, C->info.tujuan);
                if (nTujuan > maksTujuan) {
                    maksTujuan = nTujuan;
                    tujuanTerbanyak = C->info.tujuan;
                }
                C = C->next;
            }
            P = P->next;
        }
        if (maksTujuan > 0) {
            cout << "Tujuan paling sering dilayani: " << tujuanTerbanyak
                 << " (" << maksTujuan << " penerbangan)" << endl;
        } else {
            cout << "Belum ada penerbangan, tujuan belum bisa ditentukan." << endl;
        }
    }
}

void menuDelay(ListParent &L, adrNode &root) {
    string nomor = bacaTeks("Nomor penerbangan yang delay : ");
    adrParent P;
    adrChild C = findChildGlobal(L, nomor, P);
    int delay;
    int jamBaru;
    string kode;

    if (C == nullptr) {
        cout << "Penerbangan tidak ditemukan." << endl;
    } else {
        delay = bacaInt("Lama delay (menit)            : ");
        jamBaru = C->info.jam + delay;
        if (delay <= 0) {
            cout << "Lama delay harus positif." << endl;
        } else if (jamBaru > 1439) {
            cout << "Delay melewati tengah malam, tidak diproses." << endl;
        } else {
            kode = P->info.kode;
            deleteNode(root, buatInfo(kode, C->info));
            C->info.jam = jamBaru;
            insertNode(root, buatInfo(kode, C->info));
            cout << "Jam berangkat baru: " << formatJam(jamBaru) << " (posisi di BST diperbarui)." << endl;
            peringatanBentrok(root, jamBaru);
        }
    }
}

void menuAlternatif(ListParent &L, adrNode root) {
    string nomor = bacaTeks("Nomor penerbangan asal : ");
    adrParent P;
    adrChild C = findChildGlobal(L, nomor, P);
    int n = 0;

    if (C == nullptr) {
        cout << "Penerbangan tidak ditemukan." << endl;
    } else {
        cout << "Alternatif ke " << C->info.tujuan << " dari maskapai lain:" << endl;
        tampilAlternatif(root, C->info.tujuan, P->info.kode, n);
        if (n == 0) {
            cout << "(tidak ada alternatif)" << endl;
        }
    }
}

void isiDataContoh(ListParent &L, adrNode &root) {
    tambahMaskapai(L, "GA", "Garuda Indonesia", "Indonesia");
    tambahMaskapai(L, "JT", "Lion Air", "Indonesia");
    tambahMaskapai(L, "SQ", "Singapore Airlines", "Singapura");

    tambahPenerbangan(L, root, "GA", "GA101", "Jakarta", 6 * 60 + 30, 150);
    tambahPenerbangan(L, root, "GA", "GA202", "Denpasar", 9 * 60, 180);
    tambahPenerbangan(L, root, "GA", "GA303", "Jakarta", 14 * 60 + 15, 150);
    tambahPenerbangan(L, root, "JT", "JT404", "Denpasar", 9 * 60 + 20, 200);
    tambahPenerbangan(L, root, "JT", "JT505", "Surabaya", 11 * 60, 190);
    tambahPenerbangan(L, root, "JT", "JT606", "Jakarta", 18 * 60 + 45, 190);
    tambahPenerbangan(L, root, "SQ", "SQ707", "Singapura", 7 * 60 + 5, 250);
    tambahPenerbangan(L, root, "SQ", "SQ808", "Jakarta", 16 * 60, 250);
    cout << "Data contoh (3 maskapai, 8 penerbangan) dimuat." << endl;
}

void tampilMenu() {
    cout << endl;
    cout << "=========== JADWAL PENERBANGAN BANDARA ===========" << endl;
    cout << "-- MLL (Maskapai - Penerbangan) --" << endl;
    cout << " 1. Tambah maskapai (parent)" << endl;
    cout << " 2. Tambah penerbangan (child + relasi + BST)" << endl;
    cout << " 3. Hapus maskapai beserta penerbangannya" << endl;
    cout << " 4. Batalkan penerbangan (hapus dari MLL & BST)" << endl;
    cout << " 5. Hapus relasi / pindahkan penerbangan ke maskapai lain" << endl;
    cout << " 6. Cari maskapai" << endl;
    cout << " 7. Cari penerbangan" << endl;
    cout << " 8. Cek relasi maskapai - penerbangan" << endl;
    cout << " 9. Tampil semua maskapai beserta penerbangannya" << endl;
    cout << "10. Tampil semua penerbangan beserta maskapainya" << endl;
    cout << "11. Hitung jumlah penerbangan / maskapai" << endl;
    cout << "-- BST (key: jam keberangkatan) --" << endl;
    cout << "12. Cari penerbangan berdasarkan jam" << endl;
    cout << "13. Traversal in-order, pre-order, post-order" << endl;
    cout << "14. Min, max, tinggi pohon, jumlah node" << endl;
    cout << "-- Fitur khusus Topik 3 --" << endl;
    cout << "15. Jadwal keberangkatan terurut (in-order)" << endl;
    cout << "16. Penerbangan dalam rentang jam" << endl;
    cout << "17. Maskapai terbanyak & tujuan paling sering dilayani" << endl;
    cout << "-- Saran (opsional) --" << endl;
    cout << "18. Delay penerbangan (update posisi di BST + cek bentrok)" << endl;
    cout << "19. Cari penerbangan alternatif ke tujuan yang sama" << endl;
    cout << "-- Lainnya --" << endl;
    cout << "20. Muat data contoh" << endl;
    cout << " 0. Keluar" << endl;
    cout << "==================================================" << endl;
}

int main() {
    ListParent L;
    adrNode root = nullptr;
    int pilih;

    createList(L);

    do {
        tampilMenu();
        pilih = bacaInt("Pilih menu: ");
        cout << endl;

        if (pilih == 1) {
            menuTambahMaskapai(L);
        } else if (pilih == 2) {
            menuTambahPenerbangan(L, root);
        } else if (pilih == 3) {
            menuHapusMaskapai(L, root);
        } else if (pilih == 4) {
            menuBatalkan(L, root);
        } else if (pilih == 5) {
            menuPindahRelasi(L, root);
        } else if (pilih == 6) {
            menuCariMaskapai(L);
        } else if (pilih == 7) {
            menuCariPenerbangan(L);
        } else if (pilih == 8) {
            menuCekRelasi(L);
        } else if (pilih == 9) {
            showAllParent(L);
        } else if (pilih == 10) {
            showAllChild(L);
        } else if (pilih == 11) {
            menuJumlah(L);
        } else if (pilih == 12) {
            menuCariJam(root);
        } else if (pilih == 13) {
            menuTraversal(root);
        } else if (pilih == 14) {
            menuStatistikBST(root);
        } else if (pilih == 15) {
            menuJadwalTerurut(root);
        } else if (pilih == 16) {
            menuRentangJam(root);
        } else if (pilih == 17) {
            menuMaskapaiTerbanyak(L);
        } else if (pilih == 18) {
            menuDelay(L, root);
        } else if (pilih == 19) {
            menuAlternatif(L, root);
        } else if (pilih == 20) {
            isiDataContoh(L, root);
        } else if (pilih != 0) {
            cout << "Menu tidak tersedia." << endl;
        }
    } while (pilih != 0);

    cout << "Terima kasih." << endl;
    return 0;
}
