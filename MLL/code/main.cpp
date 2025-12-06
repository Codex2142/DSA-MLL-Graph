#include <iostream>
#include "MLL.h"
using namespace std;

int main()
{
    Barang *root = nullptr;
    int choice;

    do
    {
        cout << "\n==============================\n";
        cout << "     MENU GUDANG (MLL)\n";
        cout << "==============================\n";
        cout << "1. Tambah Node\n";
        cout << "2. Edit Node\n";
        cout << "3. Hapus Node\n";
        cout << "4. Cari Node\n";
        cout << "5. Tampilkan Tree\n";
        cout << "0. Keluar\n";
        cout << "==============================\n";
        cout << "Pilih: ";
        cin >> choice;
        cout << endl;

        switch (choice)
        {

        // ===============================================================
        case 1:
        {
            int id, parentId;
            string nama;

            cout << "Masukkan ID: ";
            cin >> id;
            cin.ignore();

            cout << "Masukkan Nama Node: ";
            getline(cin, nama);

            cout << "Masukkan Parent ID (0 jika root): ";
            cin >> parentId;

            Barang *newNode = createNode(id, nama);

            if (parentId == 0)
            {
                if (root == nullptr)
                {
                    root = newNode;
                }
                else
                {
                    // jika root sudah ada → jadikan sibling root
                    Barang *temp = root;
                    while (temp->next)
                        temp = temp->next;
                    temp->next = newNode;
                }
                cout << "Node berhasil dibuat sebagai ROOT.\n";
            }
            else
            {
                Barang *parent = searchNode(root, parentId);
                if (!parent)
                {
                    cout << "Parent tidak ditemukan!\n";
                }
                else
                {
                    insertChild(parent, newNode, true); // insert last
                    cout << "Node berhasil ditambahkan sebagai child.\n";
                }
            }
            break;
        }

        // ===============================================================
        case 2:
        {
            int id;
            string newName;

            cout << "Masukkan ID yang ingin diedit: ";
            cin >> id;
            cin.ignore();

            cout << "Nama baru: ";
            getline(cin, newName);

            if (editNodeById(root, id, newName))
                cout << "Node berhasil diubah.\n";
            else
                cout << "Node tidak ditemukan.\n";

            break;
        }

        // ===============================================================
        case 3:
        {
            int id;
            cout << "Masukkan ID yang ingin dihapus: ";
            cin >> id;

            if (deleteNodeById(root, id))
                cout << "Node berhasil dihapus (beserta seluruh child-nya).\n";
            else
                cout << "Node tidak ditemukan.\n";

            break;
        }

        // ===============================================================
        case 4:
        {
            int id;
            cout << "Masukkan ID yang ingin dicari: ";
            cin >> id;

            Barang *found = searchNode(root, id);

            if (found)
                cout << "Ditemukan: [" << found->id << "] " << found->nama << endl;
            else
                cout << "Node tidak ditemukan.\n";

            break;
        }

        // ===============================================================
        case 5:
        {
            if (!root)
                cout << "Tree masih kosong.\n";
            else
            {
                cout << "===== TREE GUDANG =====\n";
                displayAll(root, 0);
            }
            break;
        }

        // ===============================================================
        case 0:
            cout << "Program selesai.\n";
            break;

        default:
            cout << "Pilihan tidak valid!\n";
        }

    } while (choice != 0);

    return 0;
}
