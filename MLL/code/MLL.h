#ifndef MLL_H
#define MLL_H

#include <string>
using namespace std;

struct Barang
{
    int id;
    string nama;

    Barang *parent;
    Barang *child; // first child
    Barang *next;  // sibling
};

Barang *createNode(int id, string nama);

void insertChild(Barang *parent, Barang *newNode, bool insertLast = true);

Barang *searchNode(Barang *root, int id);

bool editNodeById(Barang *root, int id, string newName);

bool deleteNodeById(Barang *&root, int id);

void deleteSubtree(Barang *node);

void displayAll(Barang *root, int depth);

#endif
