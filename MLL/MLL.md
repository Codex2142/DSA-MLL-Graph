# Multi Linked List - DSA C++
Multi Linked List adalah struktur data yang terdiri dari dua list berbeda **(parent dan child)**, dimana salah satu list memiliki relasi untuk menghubungkan elemen parent ke data child tertentu.  

Struktur ini banyak digunakan untuk memodelkan data hirarki, kategori–produk, dosen–mahasiswa, kota–jalan, atau tim–pemain.

![Multi Linked List](img/mll.png "Multi Linked List")
## 1. Study Case

#### Data Node
|column|tipe|
|---|---|
|```id```|int|
|```nama```|string|
|```stok```|int|
|```childPointer```|pointer|
|```nextPointer```|pointer|

### Visualisasi Node
list paling adalah terdiri dari list ```parent``` kemudian dilanjut dibawahnya adalah ```child```. dibawah ini adalah visualisasi sederhana dari Single Multi Linked List
```sh
                 PARENT LIST
+======================+         +=======================+
|   data   | next | c* | -----> |   data   | next | null |
+======================+         +=======================+
        |                                |
        v                                v
    CHILD LIST 1                    CHILD LIST 2
+========================+     +========================+
|   data   | next | null |     |   data   | next | null |
+========================+     +========================+
```

### Visualisasi List
```sh
Pembersih
 ├── Deterjen
 │     ├── rinso
 │     ├── solikhin
 │     └── bukrim
 ├── Sabun
 │     └── lifeboy
 └── Shampoo

Makanan
 ├── cemilan
 ├── gorengan
 └── seger seger

minuman
 ├── anget
 ├── susu
 └── teh
```


## 2. file ```MLL.h``` dan Penjelasannya
### kode lengkapnya
```cpp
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
Barang *searchNode(Barang *root, int id);


void insertChild(Barang *parent, Barang *newNode, bool insertLast = true);

bool editNodeById(Barang *root, int id, string newName);

bool deleteNodeById(Barang *&root, int id);
void deleteSubtree(Barang *node);

void displayAll(Barang *root, int depth);

#endif
```

### Penjelasan per blok kode
Anggap ```Barang``` ini seperti kotak data di gudang yang bisa saling terhubung membentuk pohon kategori -> subkategori -> barang -> sparepart

Setiap ```Barang``` punya:

```cpp
struct Barang
{
    int id;
    string nama;
    Barang *parent;
    Barang *child; // first child
    Barang *next;  // sibling
};
```
> - id = nomor unik
>- nama = nama kategori/barang
>- parent = menunjuk ke kotak induk (kategori di atasnya)
>- child = menunjuk ke kotak anak pertama
>- next = menunjuk ke anak berikutnya (saudara kandung)

```cpp
Barang *createNode(int id, string nama);
```
Membuat kotak baru (node baru) dengan isi:
id
>- nama
>- belum punya anak
>- belum punya saudara
>- belum punya parent  

Seperti membuat rak baru tetapi belum ditaruh ke mana pun.

```cpp
Barang *searchNode(Barang *root, int id);
```

Mencari node berdasarkan ID secara rekursif:
1. Cek node ini
2. Cek semua anaknya
3. Cek semua saudaranya

Seperti mencari satu barang di seluruh gudang:
>1. Lihat ruangan ini
>2. Kalau tidak ada, lihat ruangan di dalamnya (anak)
>3. Kalau tidak ada juga, lihat ruangan sebelahnya (saudara)

```cpp
void insertChild(Barang *parent, Barang *newNode, bool insertLast = true);
```
Menambahkan node baru ke dalam child dari parent.
- Kalau ```insertLast = false``` -> taruh paling depan (first child)
- Kalau ```insertLast = true``` -> taruh paling belakang (last child)

```Parent``` = rak besar  
```Child``` = daftar barang dalam rak

```sh
Elektronik
 ├── Laptop
 └── Printer -> baru Dimas Ukin
```  
  

```cpp
bool editNodeById(Barang *root, int id, string newName);
```
>- Cari node dengan id tersebut
>- Ubah nama menjadi ```newName```
Seperti mengganti label rak/barang, misalnya
Dari "Laptop" → "Tablet"

```cpp
bool deleteNodeById(Barang *&root, int id);
```
menghapus:
- Node dengan id tersebut
- Semua anaknya (subtree)
Jika node adalah root -> root bergeser ke saudara berikutnya.

mirip seperti:  
>- Menghapus rak komputer, maka semua barang di dalam rak itu juga ikut hilang.  
>- Menghapus Kotak Laptop, maka RAM Spare dan Battery Spare juga ikut hilang.

```cpp
void deleteSubtree(Barang *node);
```

Hapus node beserta:
>- semua anak
>- semua cucu
>- semua saudara di sebelah kanan

```cpp
void displayAll(Barang *root, int depth);
```
Menampilkan seluruh struktur gudang dalam bentuk pohon.
>- depth menentukan jumlah indentasi
>- Semakin dalam letaknya -> semakin banyak spasi

```sh
- [1] Gudang Utama
  - [2] Elektronik
    - [4] Laptop
      - [6] RAM Spare
```

### Ringkasan
penjelasan menggunakan tabel
| Fungsi         | Tugas Sederhana                | Perumpamaan                               |
| -------------- | ------------------------------ | ----------------------------------------- |
| createNode     | Buat node baru                 | Bikin rak/barang baru                     |
| searchNode     | Cari node berdasarkan ID       | Mencari barang dalam semua ruangan        |
| insertChild    | Tambah anak                    | Masukkan barang ke rak                    |
| editNodeById   | Ganti nama node                | Ganti label rak                           |
| deleteNodeById | Hapus node dan seluruh anaknya | Membuang sebuah rak beserta isinya        |
| deleteSubtree  | Hapus subtree penuh            | Mengosongkan dan membuang seluruh isi rak |
| displayAll     | Cetak struktur                 | Peta gudang                               |

pointer referensi (reference to pointer)
| Bentuk          | Artinya              | Bisa ubah pointer asli? |
| --------------- | -------------------- | ----------------------- |
| `Barang* root`  | pointer biasa        |  Tidak bisa            |
| `Barang*& root` | reference ke pointer |  Bisa                  |
| `Barang** root` | pointer to pointer   |  Bisa (lebih ribet)    |

analogi:  
> ```root``` = kertas yang berisi alamat gudang utama.  
Fungsi ```deleteNodeById``` = petugas yang boleh menghapus gudang.

> Tanpa ```&```  
Kamu kasih fotokopi kertas alamat ke petugas.
Ia menghapus isi gudang, mungkin mengubah alamat baru,
tapi alamat di kertas milikmu tetap sama -> tidak ikut berubah.

> Dengan ```*&```  
Kamu memberikan kertas aslinya. Saat petugas mengganti alamat (misalnya root pindah ke next),
kertas kamu ikut berubah isi.

## 3. file ```MLL.cpp``` dan Penjelasannya
### kode lengkapnya
```cpp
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

    // rekursif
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

```

### Penjelasan Per Blok kode
```cpp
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
```
pembuatan node dengan kondisi awal, diketahui bahwa ```parent```, ```child```, ```next``` masih bernilai null  
jika ```parent``` == nullptr, maka node tersebut diletakkan paling atas  
jika ```child``` == nullptr, maka node tersebut tidak memiliki node dibawahnya  
jika ```next``` == nullptr, maka node tersebut memiliki urutan paling akhir


```cpp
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
```

| Parameter         | Artinya                                                                 |
| ----------------- | ----------------------------------------------------------------------- |
| `Barang *parent`  | Node induk yang ingin diberi anak                                       |
| `Barang *newNode` | Node baru yang akan dimasukkan ke parent                                |
| `bool insertLast` | Jika *true*, tambah di **akhir** list. jika *false*, tambah di **awal** |

kalau ```parent``` != null, maka kalian akan memasukkan Child kedalam parent
```sh
Parent
 ├─ Child 1
 ├─ Child 2
 └─ Child 3
```

```cpp
if (!parent || !newNode)
    return;
```
Kalau ```parent``` tidak ada -> tidak bisa menambahkan anak  
Kalau ```newNode``` kosong -> tidak bisa ditambahkan

```sh
newNode->parent = parent;
```
newNode sekarang resmi memiliki parent

```cpp
if (!parent->child)
{
    parent->child = newNode;
    return;
}
```
Jika induk belum memiliki anak sama sekali, maka:  
“Parent masih kosong, maka newNode menjadi anak sulung.”


```cpp
if (!insertLast)
{
    newNode->next = parent->child;
    parent->child = newNode;
    return;
}
```
“Masukkan newNode sebagai anak paling depan.”  
Sebelum diinsert:
```sh
Parent
 ├─ A (child)
 └─ B (next)
```

Sesudah Insert:
```sh
Parent
 ├─ newNode
 ├─ A (mantan child)
 └─ B 
```

Insert Last:
```cpp
Barang *temp = parent->child;
while (temp->next)
    temp = temp->next;
```
Loop ini berjalan sampai menemukan child terakhir  
dibawah ini adalah kode untuk meletakkan newNode dibelakang:  
```cpp
temp->next = newNode;
```

sebelum diinsertkan
```cpp
Parent
 ├─ A
 ├─ B
 └─ C
```
sesudah:
```cpp
Parent
 ├─ A
 ├─ B
 ├─ C
 └─ newNode <- ditambahkan di paling akhir
```

```cpp
Barang *searchNode(Barang *root, int id)
{
    if (!root)
        return nullptr;
    if (root->id == id)
        return root;

    // cari di child
    // *res = result
    Barang *res = searchNode(root->child, id);
    if (res)
        return res;

    // cari di saudara
    return searchNode(root->next, id);
}
```

>child -> anak pertama  
next -> saudara (sibling)

```cpp
if (!root)
    return nullptr;
```
Jika node yang sedang dicek ```nullptr```, pencarian gagal pada jalur ini -> kembalikan ```nullptr```.

```cpp
if (root->id == id)
    return root;
```
Jika ```id``` node sama dengan ```id``` yang ingin dicari → langsung kembalikan node tersebut.

```cpp
Barang *res = searchNode(root->child, id);
if (res)
    return res;
```
Fungsi memanggil dirinya sendiri untuk menyusuri subtree anak terlebih dahulu.
Kalau ditemukan (```res``` tidak ```nullptr```) -> langsung return hasilnya.


```cpp
return searchNode(root->next, id);
```
Jika anak-anak tidak memiliki node yang dicari, pencarian pindah ke saudara berikutnya di level yang sama

![Depth Searching](img/tree.png "Mekanisme Searching")
Breadth First Search = algoritma searching layer demi layer  
Depth First Search = algoritma searching berdasarkan kedalaman


```sh
A
├── B
│   ├── D
│   └── E
└── C
    └── F
```
>Pencarian akan jalan seperti ini:
1. cek A
2. cek child A -> B
3. cek child B -> D
4. kembali -> cek next D -> E
5. kembali -> cek next B -> C
6. cek child C -> F  
Urutan DFS.


```cpp
bool editNodeById(Barang *root, int id, string newName)
{
    Barang *target = searchNode(root, id);
    if (!target)
        return false;

    target->nama = newName;
    return true;
}
```

tutup mata kamu!, bayangkan kamu punya folder sebanyak ini:
```sh
Gudang Utama
 ├── Elektronik
 │     ├── Laptop
 │     │     ├── RAM Spare
 │     │     └── Battery Spare
 │     └── Printer
 └── Furniture
```

```cpp
Barang *target = searchNode(root, id);
```

-  ```target``` adalah pointer yang menampung hasil pencarian.
- ```searchNode(root, id)``` akan mengembalikan:
    - alamat node yang memiliki id tersebut, jika ketemu
    - ```nullptr``` jika tidak ketemu

```cpp
if (!target)
    return false;
```
```!target``` berarti ```target == nullptr```.  
Jika tidak ketemu → pengeditan gagal, return ```false```.


```cpp
target->nama = newName;
```
Ini mengganti nama node yang ditemukan.

```cpp
return true;
```
Artinya pengeditan berhasil dilakukan.


```cpp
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
```
```deleteSubtree``` = Menghapus seluruh cabang mulai dari node ini dan semua anak-anaknya

```sh
Elektronik
 ├── Laptop
 │     ├── Baterai
 │     └── RAM
 └── Printer
```
Kalau kita hapus "```Laptop```", maka ```Laptop``` + ```Baterai``` + ```RAM``` semuanya ikut terhapus.
Itu yang dilakukan ```deleteSubtree```.

```cpp
void deleteSubtree(Barang *node)
{
    if (!node)
        return;
```
Jika node kosong (NULL), langsung keluar.
(Misalnya sudah tidak ada barangnya.)

```cpp
deleteSubtree(node->child);
```
Hapus dulu anak pertamanya (dan seluruh keturunannya).
Sebelum kita hapus folder ini, hapus dulu semua folder di dalamnya.


```cpp
Barang *temp = node->next;
```
Simpan alamat saudaranya.
Ini penting supaya kita tahu saudara mana yang harus dihapus berikutnya.
```cpp
deleteSubtree(node->next);
```
Hapus semua saudara dari node ini

```cpp
   delete node;
}
```
Setelah semua anak dan saudara selesai dihapus, barulah node ini dihapus

Perumpamaan sederhana:  
Bayangkan node sebagai pohon keluarga:

Jika menghapus seorang ```“ayah”```,
maka:
- ```anaknya``` ikut hilang  
- ```cucunya``` ikut hilang  
- ```saudara``` kandung ayah ikut hilang  
- ```anak``` dari ```saudara``` juga hilang  
Semua dalam satu runtunan.

```deleteNodeById``` = Menghapus satu node tertentu berdasarkan ID.  
Hapus kategori dengan ID 5, tapi jangan hapus saudara-saudaranya
```cpp
if (!root)
    return false;
```
Kalau pohon kosong -> tidak bisa menghapus apa-apa.

```cpp
if (root->id == id)
{
    Barang *del = root;
    root = root->next; // pindahkan root
```
Jika node yang ingin dihapus adalah akar, maka:
- pindahkan root ke saudara sebelahnya
- jangan sampai saudara ikut terhapus


```cpp
    del->next = nullptr; // HINDARI delete sibling!
    deleteSubtree(del);
    return true;
}
```

- Memutus hubungan dengan saudara (next = nullptr)
- Baru hapus seluruh subtree  
Kalau tidak diputus -> semua saudara root akan ikut terhapus


```cpp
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
```
Kita mencari node di antara anak-anak root.
- Kalau node yang dihapus bukan anak pertama -> sambungkan prev -> next
- Kalau node yang dihapus anak pertama -> geser child ke next

```cpp
    curr->next = nullptr; // HINDARI delete sibling
    deleteSubtree(curr);
    return true;
}
```
Sama seperti kasus root:
- putuskan hubungan dengan saudaranya
- hapus seluruh subtree node itu

```cpp
if (deleteNodeById(root->child, id))
    return true;
return deleteNodeById(root->next, id);
```
“Kalau tidak ketemu di anak, cari di semua cucu.  
Kalau tidak ketemu juga, cari di saudara.”

| Fungsi                     | Tugas                                                                        | Perumpamaan                                                                     |
| -------------------------- | ---------------------------------------------------------------------------- | ------------------------------------------------------------------------------- |
| `deleteSubtree(node)`      | Menghapus node + seluruh keturunannya                                        | Menghapus 1 folder beserta semua isi dan subfoldernya                           |
| `deleteNodeById(root, id)` | Cari node tertentu lalu hapus (dengan semua anak), tapi jangan hapus saudara | Menghapus 1 folder tertentu tapi tidak menghapus folder lain di level yang sama |

```cpp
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
```
output akan ditampilkan seperti yang ada diabawh ini:
```sh
- [1] Elektronik
  - [2] Laptop
    - [5] RAM
  - [3] Printer
  - [4] Kamera
```

```cpp
void displayAll(Barang *root, int depth)
{
    if (!root)
        return;
```
Jika node kosong → berhenti.  
Ini penting agar rekursi tidak masuk ke memori yang tidak ada.

```cpp
for (int i = 0; i < depth; i++)
    cout << "  ";
```
```depth``` menyatakan seberapa dalam node tersebut berada di dalam pohon.  
Semakin dalam -> semakin banyak spasi.

```cpp
displayAll(root->child, depth + 1);
```
Masuk ke anak-anak node ini.  
```depth + 1``` artinya:  
Setiap masuk ke anak → geser ke kanan 1 tab (tambah indentasi).  

```cpp
displayAll(root->next, depth);
```
Setelah selesai dengan anak-anaknya, tampilkan saudara-saudara node ini.  
Indentasi tetap sama karena saudara berada di level yang sama.  
Perumpamaan:  
Setelah mencetak “Laptop”, lalu print "Printer", lalu "Kamera". Semuanya sejajar.

```cpp
Kakek
  Anak pertama
    Cucu pertama
    Cucu kedua
  Anak kedua
```

| Bagian                               | Fungsi                         |
| ------------------------------------ | ------------------------------ |
| `depth`                              | mengatur seberapa banyak spasi |
| `displayAll(root->child, depth + 1)` | tampilkan anak (lebih dalam)   |
| `displayAll(root->next, depth)`      | tampilkan saudara (sejajar)    |
