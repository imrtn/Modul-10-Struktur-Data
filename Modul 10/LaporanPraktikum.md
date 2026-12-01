# <h1 align="center">Laporan Praktikum Modul 10 - TREE (BAGIAN PERTAMA) </h1>

<p align="center">Imroatun Sholikha - 109082500111</p>

## **Dasar Teori**

Tree merupakan salah satu struktur data non-linear yang memiliki hubungan hierarki antar elemen. Setiap elemen pada tree disebut node, dengan satu node utama yang disebut root sebagai akar. Salah satu jenis tree adalah Binary Tree, yaitu struktur data yang setiap node-nya memiliki maksimal dua anak, yaitu anak kiri (left child) dan anak kanan (right child). Binary Search Tree (BST) merupakan pengembangan dari Binary Tree yang memiliki aturan pengurutan data, yaitu nilai pada subtree kiri lebih kecil dari parent, sedangkan nilai pada subtree kanan lebih besar dari parent. Struktur ini dapat digunakan untuk mempermudah proses pencarian, penambahan, dan penghapusan data. [1][2]

**A. Insert**

Insert merupakan operasi untuk menambahkan node baru ke dalam Binary Search Tree. Proses penambahan dilakukan dengan membandingkan nilai node yang akan dimasukkan dengan nilai pada root. Jika nilainya lebih kecil, node ditempatkan pada subtree kiri, sedangkan jika lebih besar, node ditempatkan pada subtree kanan. Proses tersebut dilakukan hingga ditemukan posisi yang sesuai agar aturan BST tetap terpenuhi. [1][2]

**B. Search**

Search merupakan operasi untuk mencari data tertentu di dalam Binary Search Tree. Pencarian dimulai dari root dengan membandingkan nilai yang dicari dengan nilai node saat ini. Jika nilai yang dicari lebih kecil, pencarian dilanjutkan ke subtree kiri. Sebaliknya, jika lebih besar, pencarian dilanjutkan ke subtree kanan. Proses ini dilakukan hingga data ditemukan atau mencapai node NULL yang menandakan bahwa data tidak tersedia. [1][2]


## Guided

### 1. 


## bst.h

```C++

#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif

```

## bst.cpp

```C++

#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}

```

## main.cpp

```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}

```

## Unguided

### 1. Buatlah ADT Binary Search Tree menggunakan Linked list sebagai berikut di dalam file “bstree.h”:

## bstree.h

```C++

#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
#define Nil NULL
using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};


address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);


int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

void printPreorder(address root);
void printPostorder(address root);

#endif


```
Kode ini berisi deklarasi ADT Binary Search Tree dengan representasi linked list. Nil didefinisikan sebagai NULL, infotype sebagai integer, dan address sebagai pointer ke Node. Struct Node menyimpan info serta pointer left dan right untuk anak kiri dan kanan. Header ini mendeklarasikan alokasi, insertNode, findNode, dan printInorder untuk operasi dasar, hitungJumlahNode, hitungTotalInfo, dan hitungKedalaman untuk perhitungan pada tree, serta printPreorder dan printPostorder untuk penelusuran. Include guard BSTREE_H mencegah header di-include lebih dari satu kali.

## bstree.cpp

```C++

#include "bstree.h"

address alokasi(infotype x) {
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
    
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    }
    if (x < root->info) {
        return findNode(x, root->left);
    }
    return findNode(x, root->right);
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) return 0;
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}


int hitungTotalInfo(address root, int start) {
    if (root == Nil) return start;
    start += root->info;
    start = hitungTotalInfo(root->left, start);
    return hitungTotalInfo(root->right, start);
}


int hitungKedalaman(address root, int start) {
    if (root == Nil) return start;
    int kiri  = hitungKedalaman(root->left,  start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    return (kiri > kanan) ? kiri : kanan;
}

void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}

```
Kode ini berisi implementasi dari fungsi dan prosedur yang telah dideklarasikan di bstree.h, dan seluruhnya ditulis secara rekursif. alokasi membuat node baru dengan anak kiri dan kanan Nil, insertNode menyisipkan data ke subtree kiri jika lebih kecil dan ke subtree kanan jika lebih besar (data duplikat diabaikan), sedangkan findNode mencari data dengan cara yang sama dan mengembalikan alamat node atau Nil jika tidak ditemukan. printInorder menampilkan isi tree secara terurut naik, printPreorder menampilkan root lebih dulu, dan printPostorder menampilkan root paling akhir. Terakhir, hitungJumlahNode menghitung banyak node, hitungTotalInfo menjumlahkan seluruh info node, dan hitungKedalaman mencari jumlah node pada cabang terpanjang.

## main.cpp

```C++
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


```
Kode ini digunakan untuk menguji implementasi ADT pada bstree.cpp. Program menyisipkan data 1, 2, 6, 4, 5, 3, 6, 7 ke dalam tree, lalu menampilkan isi tree secara in-order beserta kedalaman, jumlah node, dan total info. Program juga menguji findNode dengan mencari angka 4 dan 99. Setelah itu, program membangun tree pada Gambar 10-18 dengan menyisipkan data 6, 4, 7, 2, 5, 1, 3, kemudian menampilkannya secara pre-order dan post-order.

### Output Unguided 1 :

##### Output 1

![Screenshot Output Unguided](https://github.com/imrtn/Modul-10-Struktur-Data/blob/3af6ec41a2f1258c40f8cbeb4808fe6b745fda1e/Modul%2010/Output/output.png)


## Kesimpulan

Binary Search Tree (BST) dapat digunakan untuk mengelola data dengan aturan nilai yang lebih kecil ditempatkan di sebelah kiri dan nilai yang lebih besar di sebelah kanan. Pada bagian Guided, program berhasil menerapkan operasi Insert, Delete, Search, serta menampilkan data menggunakan PreOrder, InOrder, dan PostOrder. Program juga dilengkapi fungsi untuk menghitung jumlah node dan tinggi tree, serta mencari node paling kiri dan paling kanan. Pada bagian Unguided, implementasi BST menggunakan linked list berhasil menerapkan penambahan dan pencarian data, menampilkan data secara traversal, serta menghitung jumlah node, total nilai, dan kedalaman tree. Dengan praktikum ini, dapat dipahami bagaimana BST bekerja dalam menyimpan, mencari, dan mengelola data secara terstruktur.

## Referensi

[1] Fakultas Informatika, Telkom University. (n.d.). Modul 10: Tree (Bagian Pertama). Modul Praktikum Struktur Data, hlm. 77–84.

[2] Widodo, N. U. A. (2018). Aplikasi Binary Search Tree Sebagai Metode Pencarian Dalam Kamus. Makalah IF2120 Matematika Diskrit, Semester I Tahun 2018/2019.
