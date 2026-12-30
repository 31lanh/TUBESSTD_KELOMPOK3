#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct Maskapai {
    string kode;
    string nama;
    string negara;
};

struct Penerbangan {
    string nomor;
    string tujuan;
    int jam;
    int kapasitas;
};

typedef struct elmChild *adrChild;
typedef struct elmParent *adrParent;

struct elmChild {
    Penerbangan info;
    adrChild next;
};

struct elmParent {
    Maskapai info;
    adrChild firstChild;
    adrParent next;
};

struct ListParent {
    adrParent first;
    adrParent last;
};

void createList(ListParent &L);
adrParent createParent(Maskapai x);
adrChild createChild(Penerbangan x);

void insertParentLast(ListParent &L, adrParent P);
void insertChildFirst(adrParent P, adrChild C);

void deleteParent(ListParent &L, string kode, bool &ok);
void deleteChild(adrParent P, string nomor, bool &ok);
void deleteRelasi(adrParent P, string nomor, adrChild &C);

adrParent findParent(ListParent L, string kode);
adrChild findChild(adrParent P, string nomor);
adrChild findChildGlobal(ListParent L, string nomor, adrParent &P);
bool isRelated(ListParent L, string kode, string nomor);

string formatJam(int menit);
void tampilChild(adrChild C);
void showAllParent(ListParent L);
void showAllChild(ListParent L);
int countChild(adrParent P);
int countParentOfChild(ListParent L, string nomor);

#endif // MLL_H_INCLUDED
