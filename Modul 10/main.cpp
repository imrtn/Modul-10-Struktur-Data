#include <iostream>
#include "bstree.h"
using namespace std;

int main() {
    
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);  
    insertNode(root, 7);
    printInorder(root);
    cout << "\n";
    cout << "kedalaman   : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node : " << hitungJumlahNode(root) << endl;
    cout << "total       : " << hitungTotalInfo(root, 0) << endl;

    address cari = findNode(4, root);
    cout << "cari 4      : " << (cari ? "ditemukan" : "tidak ada") << endl;
    cari = findNode(99, root);
    cout << "cari 99     : " << (cari ? "ditemukan" : "tidak ada") << endl;

    
    cout << "\nTree Gambar 10-18" << endl;
    address t = Nil;
    int data[] = {6, 4, 7, 2, 5, 1, 3};
    for (int i = 0; i < 7; i++) insertNode(t, data[i]);

    cout << "Pre-order  : ";
    printPreorder(t);
    cout << "\nPost-order : ";
    printPostorder(t);
    cout << endl;
    return 0;
}
