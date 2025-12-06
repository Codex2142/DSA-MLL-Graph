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


## 2. file ```MLL.h``` dan penjelasannya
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