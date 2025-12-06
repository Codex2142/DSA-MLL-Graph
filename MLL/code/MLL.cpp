#include "MLL.h"
#include <iostream>
using namespace std;

Barang *createNode(int id, string nama)
{
    Barang *newNode = new Barang;
    newNode->id = id;
    newNode->nama = nama;
    newNode->parent = nullptr;
    newNode->child = nullptr;
    newNode->next = nullptr;
    return newNode;
}

// ===================== INSERT =============================
void insertChild(Barang *parent, Barang *newNode, bool insertLast)
{
    if (!parent || !newNode)
        return;

    newNode->parent = parent;

    if (!parent->child)
    {
        parent->child = newNode;
        return;
    }

    if (!insertLast)
    {
        // insert first
        newNode->next = parent->child;
        parent->child = newNode;
        return;
    }

    // insert last
    Barang *temp = parent->child;
    while (temp->next)
        temp = temp->next;

    temp->next = newNode;
}

// ===================== SEARCH (REKURSIF) ===================
Barang *searchNode(Barang *root, int id)
{
    if (!root)
        return nullptr;
    if (root->id == id)
        return root;

    // cari di child
    Barang *res = searchNode(root->child, id);
    if (res)
        return res;

    // cari di saudara
    return searchNode(root->next, id);
}

// ===================== EDIT NODE ===========================
bool editNodeById(Barang *root, int id, string newName)
{
    Barang *target = searchNode(root, id);
    if (!target)
        return false;

    target->nama = newName;
    return true;
}

// ===================== DELETE ==============================
void deleteSubtree(Barang *node)
{
    if (!node)
        return;

    deleteSubtree(node->child);
    Barang *temp = node->next;
    deleteSubtree(node->next);

    delete node;
}

// Hapus node by ID
bool deleteNodeById(Barang *&root, int id)
{
    if (!root)
        return false;

    // kasus root dihapus
    if (root->id == id)
    {
        Barang *del = root;
        root = root->next; // pindahkan root

        del->next = nullptr; // HINDARI delete sibling!
        deleteSubtree(del);
        return true;
    }

    // cari di child (linked list horizontal)
    Barang *curr = root->child;
    Barang *prev = nullptr;

    while (curr)
    {
        if (curr->id == id)
        {
            if (prev)
                prev->next = curr->next;
            else
                root->child = curr->next;

            curr->next = nullptr; // HINDARI delete sibling
            deleteSubtree(curr);
            return true;
        }
        prev = curr;
        curr = curr->next;
    }

    // recursive
    if (deleteNodeById(root->child, id))
        return true;
    return deleteNodeById(root->next, id);
}

void displayAll(Barang *root, int depth)
{
    if (!root)
        return;

    // Print indent
    for (int i = 0; i < depth; i++)
        cout << "  ";

    // Print node
    cout << "- [" << root->id << "] " << root->nama << endl;

    // Rekursif ke child
    displayAll(root->child, depth + 1);

    // Rekursif ke sibling (next)
    displayAll(root->next, depth);
}
