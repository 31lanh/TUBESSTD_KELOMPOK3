#include "bst.h"
#include "mll.h"

adrNode createNode(InfoJadwal x) {
    adrNode p = new nodeBST;
    p->info = x;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

int bandingkan(InfoJadwal a, InfoJadwal b) {
    int hasil;
    if (a.jam < b.jam) {
        hasil = -1;
    } else if (a.jam > b.jam) {
        hasil = 1;
    } else if (a.nomor < b.nomor) {
        hasil = -1;
    } else if (a.nomor > b.nomor) {
        hasil = 1;
    } else {
        hasil = 0;
    }
    return hasil;
}

void insertNode(adrNode &root, InfoJadwal x) {
    if (root == nullptr) {
        root = createNode(x);
    } else if (bandingkan(x, root->info) < 0) {
        insertNode(root->left, x);
    } else if (bandingkan(x, root->info) > 0) {
        insertNode(root->right, x);
    }
}

adrNode searchJam(adrNode root, int jam) {
    adrNode hasil = nullptr;
    if (root != nullptr) {
        if (jam == root->info.jam) {
            hasil = root;
        } else if (jam < root->info.jam) {
            hasil = searchJam(root->left, jam);
        } else {
            hasil = searchJam(root->right, jam);
        }
    }
    return hasil;
}

adrNode searchNode(adrNode root, InfoJadwal x) {
    adrNode hasil = nullptr;
    if (root != nullptr) {
        if (bandingkan(x, root->info) == 0) {
            hasil = root;
        } else if (bandingkan(x, root->info) < 0) {
            hasil = searchNode(root->left, x);
        } else {
            hasil = searchNode(root->right, x);
        }
    }
    return hasil;
}

adrNode findMin(adrNode root) {
    adrNode p = root;
    if (p != nullptr) {
        while (p->left != nullptr) {
            p = p->left;
        }
    }
    return p;
}

adrNode findMax(adrNode root) {
    adrNode p = root;
    if (p != nullptr) {
        while (p->right != nullptr) {
            p = p->right;
        }
    }
    return p;
}

void deleteNode(adrNode &root, InfoJadwal x) {
    adrNode t;
    adrNode m;
    int c;

    if (root != nullptr) {
        c = bandingkan(x, root->info);
        if (c < 0) {
            deleteNode(root->left, x);
        } else if (c > 0) {
            deleteNode(root->right, x);
        } else {
            if (root->left == nullptr && root->right == nullptr) {
                delete root;
                root = nullptr;
            } else if (root->left == nullptr) {
                t = root;
                root = root->right;
                delete t;
            } else if (root->right == nullptr) {
                t = root;
                root = root->left;
                delete t;
            } else {
                m = findMin(root->right);
                root->info = m->info;
                deleteNode(root->right, m->info);
            }
        }
    }
}

void tampilNode(adrNode p) {
    cout << "[" << formatJam(p->info.jam) << " | " << p->info.jam << " mnt] "
         << p->info.nomor << " | " << p->info.kodeMaskapai
         << " | tujuan: " << p->info.tujuan << endl;
}

void inOrder(adrNode root) {
    if (root != nullptr) {
        inOrder(root->left);
        tampilNode(root);
        inOrder(root->right);
    }
}

void preOrder(adrNode root) {
    if (root != nullptr) {
        tampilNode(root);
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrNode root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        tampilNode(root);
    }
}

int tinggi(adrNode root) {
    int h = 0;
    int a;
    int b;
    if (root != nullptr) {
        a = tinggi(root->left);
        b = tinggi(root->right);
        if (a > b) {
            h = a + 1;
        } else {
            h = b + 1;
        }
    }
    return h;
}

int jumlahNode(adrNode root) {
    int n = 0;
    if (root != nullptr) {
        n = 1 + jumlahNode(root->left) + jumlahNode(root->right);
    }
    return n;
}

void tampilRange(adrNode root, int lo, int hi) {
    if (root != nullptr) {
        if (root->info.jam >= lo) {
            tampilRange(root->left, lo, hi);
        }
        if (root->info.jam >= lo && root->info.jam <= hi) {
            tampilNode(root);
        }
        if (root->info.jam <= hi) {
            tampilRange(root->right, lo, hi);
        }
    }
}

int countRange(adrNode root, int lo, int hi) {
    int n = 0;
    if (root != nullptr) {
        if (root->info.jam >= lo) {
            n = n + countRange(root->left, lo, hi);
        }
        if (root->info.jam >= lo && root->info.jam <= hi) {
            n = n + 1;
        }
        if (root->info.jam <= hi) {
            n = n + countRange(root->right, lo, hi);
        }
    }
    return n;
}

void tampilAlternatif(adrNode root, string tujuan, string kodeAsal, int &n) {
    if (root != nullptr) {
        tampilAlternatif(root->left, tujuan, kodeAsal, n);
        if (root->info.tujuan == tujuan && root->info.kodeMaskapai != kodeAsal) {
            tampilNode(root);
            n++;
        }
        tampilAlternatif(root->right, tujuan, kodeAsal, n);
    }
}
