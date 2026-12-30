#include "mll.h"

void createList(ListParent &L) {
    L.first = nullptr;
    L.last = nullptr;
}

adrParent createParent(Maskapai x) {
    adrParent P = new elmParent;
    P->info = x;
    P->firstChild = nullptr;
    P->next = nullptr;
    return P;
}

adrChild createChild(Penerbangan x) {
    adrChild C = new elmChild;
    C->info = x;
    C->next = nullptr;
    return C;
}

void insertParentLast(ListParent &L, adrParent P) {
    if (L.first == nullptr) {
        L.first = P;
        L.last = P;
    } else {
        L.last->next = P;
        L.last = P;
    }
}

void insertChildFirst(adrParent P, adrChild C) {
    C->next = P->firstChild;
    P->firstChild = C;
}

void deleteParent(ListParent &L, string kode, bool &ok) {
    adrParent P = nullptr;
    adrParent Q;
    adrChild C;
    adrChild temp;

    ok = false;
    if (L.first != nullptr) {
        if (L.first->info.kode == kode) {
            P = L.first;
            L.first = P->next;
            if (L.first == nullptr) {
                L.last = nullptr;
            }
        } else {
            Q = L.first;
            while (Q->next != nullptr && Q->next->info.kode != kode) {
                Q = Q->next;
            }
            if (Q->next != nullptr) {
                P = Q->next;
                Q->next = P->next;
                if (P == L.last) {
                    L.last = Q;
                }
            }
        }
        if (P != nullptr) {
            C = P->firstChild;
            while (C != nullptr) {
                temp = C;
                C = C->next;
                delete temp;
            }
            delete P;
            ok = true;
        }
    }
}

void deleteChild(adrParent P, string nomor, bool &ok) {
    adrChild C;
    deleteRelasi(P, nomor, C);
    if (C != nullptr) {
        delete C;
        ok = true;
    } else {
        ok = false;
    }
}

void deleteRelasi(adrParent P, string nomor, adrChild &C) {
    adrChild Q;

    C = nullptr;
    if (P->firstChild != nullptr) {
        if (P->firstChild->info.nomor == nomor) {
            C = P->firstChild;
            P->firstChild = C->next;
        } else {
            Q = P->firstChild;
            while (Q->next != nullptr && Q->next->info.nomor != nomor) {
                Q = Q->next;
            }
            if (Q->next != nullptr) {
                C = Q->next;
                Q->next = C->next;
            }
        }
        if (C != nullptr) {
            C->next = nullptr;
        }
    }
}

adrParent findParent(ListParent L, string kode) {
    adrParent P = L.first;
    while (P != nullptr && P->info.kode != kode) {
        P = P->next;
    }
    return P;
}

adrChild findChild(adrParent P, string nomor) {
    adrChild C = P->firstChild;
    while (C != nullptr && C->info.nomor != nomor) {
        C = C->next;
    }
    return C;
}

adrChild findChildGlobal(ListParent L, string nomor, adrParent &P) {
    adrChild C = nullptr;
    P = L.first;
    while (P != nullptr && C == nullptr) {
        C = findChild(P, nomor);
        if (C == nullptr) {
            P = P->next;
        }
    }
    return C;
}

bool isRelated(ListParent L, string kode, string nomor) {
    bool hasil = false;
    adrParent P = findParent(L, kode);
    if (P != nullptr) {
        hasil = (findChild(P, nomor) != nullptr);
    }
    return hasil;
}

string formatJam(int menit) {
    int h = menit / 60;
    int m = menit % 60;
    string s = "";
    if (h < 10) {
        s = s + "0";
    }
    s = s + to_string(h) + ":";
    if (m < 10) {
        s = s + "0";
    }
    s = s + to_string(m);
    return s;
}

void tampilChild(adrChild C) {
    cout << C->info.nomor << " | tujuan: " << C->info.tujuan
         << " | berangkat: " << formatJam(C->info.jam)
         << " (" << C->info.jam << " mnt) | kapasitas: " << C->info.kapasitas;
}

void showAllParent(ListParent L) {
    adrParent P = L.first;
    adrChild C;

    if (P == nullptr) {
        cout << "(belum ada maskapai)" << endl;
    }
    while (P != nullptr) {
        cout << "[" << P->info.kode << "] " << P->info.nama << " - "
             << P->info.negara << " | jumlah penerbangan: " << countChild(P) << endl;
        C = P->firstChild;
        if (C == nullptr) {
            cout << "    (tidak ada penerbangan)" << endl;
        }
        while (C != nullptr) {
            cout << "    - ";
            tampilChild(C);
            cout << endl;
            C = C->next;
        }
        P = P->next;
    }
}

void showAllChild(ListParent L) {
    adrParent P = L.first;
    adrChild C;
    int n = 0;

    while (P != nullptr) {
        C = P->firstChild;
        while (C != nullptr) {
            tampilChild(C);
            cout << " | maskapai: " << P->info.nama << " (" << P->info.kode << ")" << endl;
            n++;
            C = C->next;
        }
        P = P->next;
    }
    if (n == 0) {
        cout << "(belum ada penerbangan)" << endl;
    }
}

int countChild(adrParent P) {
    int n = 0;
    adrChild C = P->firstChild;
    while (C != nullptr) {
        n++;
        C = C->next;
    }
    return n;
}

int countParentOfChild(ListParent L, string nomor) {
    int n = 0;
    adrParent P = L.first;
    while (P != nullptr) {
        if (findChild(P, nomor) != nullptr) {
            n++;
        }
        P = P->next;
    }
    return n;
}
