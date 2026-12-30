#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct InfoJadwal {
    int jam;
    string nomor;
    string kodeMaskapai;
    string tujuan;
};

typedef struct nodeBST *adrNode;

struct nodeBST {
    InfoJadwal info;
    adrNode left;
    adrNode right;
};

adrNode createNode(InfoJadwal x);
int bandingkan(InfoJadwal a, InfoJadwal b);

void insertNode(adrNode &root, InfoJadwal x);
adrNode searchJam(adrNode root, int jam);
adrNode searchNode(adrNode root, InfoJadwal x);
void deleteNode(adrNode &root, InfoJadwal x);
void inOrder(adrNode root);
void preOrder(adrNode root);
void postOrder(adrNode root);
adrNode findMin(adrNode root);
adrNode findMax(adrNode root);
int tinggi(adrNode root);
int jumlahNode(adrNode root);

void tampilNode(adrNode p);
void tampilRange(adrNode root, int lo, int hi);
int countRange(adrNode root, int lo, int hi);
void tampilAlternatif(adrNode root, string tujuan, string kodeAsal, int &n);

#endif // BST_H_INCLUDED
