#ifndef TREE_H
#define TREE_H

#include <iostream>
using namespace std;

typedef int infotype;

struct Tree
{
    infotype info;
    Tree *left;
    Tree *right;
};

typedef Tree *adrNode;

// membuat node baru
adrNode newNode(infotype x);

// mencari node dengan metode rekursif
adrNode findNode(adrNode root, infotype x);

// menyisipkan node ke tree
void insertNode(adrNode &root, adrNode p);

// tranversal preorder
void printPreOrder(adrNode root);

// print keturunan
void printDescendant(adrNode root, infotype x);

// menjumlahkan node
int sumNode(adrNode root);

// menghitung jumlah daun
int countLeaves(adrNode root);

// menghitung tinggi tree
int heightTree(adrNode root);

#endif
