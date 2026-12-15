# E-Commerce Marketplace Management System

Sistem manajemen data *marketplace* berbasis terminal (CLI) yang dibangun menggunakan bahasa **C++** dengan implementasi struktur data **Multi-Linked List (MLL) relasi 1-to-Many**. Setiap *Seller* (Parent) terhubung langsung dengan daftar *Produk* (Child) yang dimilikinya.

---

#Anggota Kelompok
1.Fahri Al Fahidi Husni
2.Arbani Ihsan
3.Aishara Alula Myiesha Jenna



## Fitur Utama

1. **Manajemen Seller (Parent)**
   * **Tambah Seller (`Menu 1`):** Menampilkan daftar ID Seller yang sudah terdaftar, validasi keunikan ID (`SLR..`), serta pemilihan kategori berbasis angka dengan opsi menambah kategori baru secara dinamis.
   * **Tampilkan Seller (`Menu 3`):** Menampilkan seluruh data seller atau memfilter seller berdasarkan kategori yang dipilih.
   * **Cari Seller (`Menu 5`):** Pencarian berdasarkan **ID Seller** maupun **Nama Seller / Nama Toko**.
   * **Hapus Seller (`Menu 9`):** Menghapus seller berdasarkan ID sekaligus membersihkan seluruh node produk yang dimilikinya secara otomatis (*memory leak safe*).

2. **Manajemen Produk (Child)**
   * **Tambah Produk (`Menu 2`):** Menambahkan produk ke seller tertentu dengan validasi keunikan ID Produk (`PRD..`) secara global, validasi input integer untuk harga & stok, serta pemilihan kategori produk berbasis angka.
   * **Tampilkan Produk (`Menu 4`):** Menampilkan seluruh produk, filter berdasarkan kategori seller, filter berdasarkan kategori produk, atau menampilkan produk milik seller tertentu.
   * **Cari Produk (`Menu 6`):** Pencarian produk secara global berdasarkan **ID Produk** atau **Nama Produk** beserta informasi toko pemiliknya.
   * **Ubah Produk (`Menu 7`):** Memperbarui nama, harga, stok, dan kategori produk dengan validasi ketat untuk input angka bulat (*integer*).
   * **Hapus Produk (`Menu 8`):** Menghapus produk tertentu milik suatu seller langsung berdasarkan **ID Produk**.

3. **Pencarian Lanjutan & Pengurutan**
   * **Sorting Produk (`Menu 10`):** Mengurutkan daftar produk pada seller tertentu menggunakan algoritma *Bubble Sort* berdasarkan:
     * Harga Termurah (*Ascending*)
     * Harga Termahal (*Descending*)
     * Stok Terbanyak (*Descending*)
     * Stok Tersedikit (*Ascending*)
   * **Filter Range Harga (`Menu 11`):** Mencari produk berdasarkan kategori dan rentang harga (*preset* maupun input kustom dengan penukaran otomatis jika harga minimum lebih besar dari maksimum).

4. **Kategori Dinamis & Data Awal (*Dummy Data*)**
   * Pemilihan kategori pada seluruh menu menggunakan input angka (`1..N`) serta opsi `0` untuk menambahkan kategori baru secara otomatis.
   * Dilengkapi data awal siap pakai sebanyak **21 Seller (`SLR01`–`SLR21`)** dan **41 Produk (`PRD01`–`PRD41`)** dari berbagai kategori.

---

## Struktur Proyek

```text
├── header.h    # Definisi struct MLL (ListSeller, elmSeller, elmProduk), DaftarKategori, dan deklarasi fungsi
├── code.cpp    # Implementasi primitif linked list, tampilan tabel rapi (<iomanip>), sorting, dan dummy data
└── main.cpp    # Antarmuka menu interaktif CLI dan validasi input pengguna
```

---

## Struktur Data (Multi-Linked List)

* **Parent (`elmSeller`):** Menyimpan `idSeller`, `namaSeller`, `namaToko`, `noTelp`, `alamat`, `kategori`, pointer `next` ke seller berikutnya, dan pointer `firstProduk` ke daftar produk miliknya.
* **Child (`elmProduk`):** Menyimpan `idProduk`, `namaProduk`, `harga`, `stok`, `kategori`, dan pointer `next` ke produk berikutnya di toko yang sama.

---

## Cara Menjalankan Program

Pastikan kompiler C++ (seperti `g++`) sudah terpasang di sistem Anda.

1. **Kompilasi kode sumber:**
   ```bash
   g++ main.cpp code.cpp -o marketplace
   ```

2. **Jalankan program:**
   * **Windows:**
     ```bash
     marketplace.exe
     ```
   * **Linux / macOS:**
     ```bash
     ./marketplace
     ```

---

## Catatan Penggunaan

* **Format Teks (String):** Input nama seller, nama toko, nama produk, kategori baru, dan alamat dibaca menggunakan `cin >>`, sehingga gunakan tanda hubung bawah (`_`) sebagai pengganti spasi (contoh: `Budi_Elektronik`, `Laptop_Gaming`).
* **Format ID:** Gunakan awalan `SLR` untuk ID Seller (contoh: `SLR22`) dan awalan `PRD` untuk ID Produk (contoh: `PRD42`).
