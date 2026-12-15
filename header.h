#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

struct infotypeSeller {
    string idSeller;
    string namaSeller;
    string namaToko;
    string noTelp;
    string alamat;
    string kategori;
};

struct infotypeProduk {
    string idProduk;
    string namaProduk;
    int harga;
    int stok;
    string kategori;
};

struct DaftarKategori {
    string nama[100];
    int jumlah;
};

typedef struct elmSeller *adrSeller;
typedef struct elmProduk *adrProduk;

struct elmProduk {
    infotypeProduk info;
    adrProduk next;
};

struct elmSeller {
    infotypeSeller info;
    adrSeller next;
    adrProduk firstProduk;
};

struct ListSeller {
    adrSeller first;
};

// Manajemen Kategori
void initKategori(DaftarKategori &katSeller, DaftarKategori &katProduk, ListSeller L);
void tambahKategoriUnik(DaftarKategori &K, string namaKategori);

// Primitif Seller
void createListSeller(ListSeller &L);
adrSeller alokasiSeller(infotypeSeller x);
adrProduk alokasiProduk(infotypeProduk x);
void insertLastSeller(ListSeller &L, adrSeller P);
adrSeller findSeller(ListSeller L, string idSeller);
adrSeller findSellerByNama(ListSeller L, string nama);
void showAllSeller(ListSeller L);
void showAllIDSeller(ListSeller L);
void showSellerByKategori(ListSeller L, string kategori);
void deleteFirstSeller(ListSeller &L, adrSeller &P);
void deleteSellerByID(ListSeller &L, string idSeller, bool &berhasil);

// Primitif Produk
void insertFirstProduk(adrSeller S, adrProduk P);
adrProduk findProduk(ListSeller L, string idProduk, adrSeller &pemilik);
adrProduk findProdukByNama(ListSeller L, string namaProduk, adrSeller &pemilik);
adrProduk findProdukInSeller(adrSeller S, string idProduk);
void showProdukBySeller(adrSeller S);
void showAllProduk(ListSeller L);
void showProdukByKategoriSeller(ListSeller L, string kategoriSeller);
void showProdukByKategoriProduk(ListSeller L, string kategoriProduk);
void cariProdukByKategoriDanHarga(ListSeller L, string kategori, int minHarga, int maxHarga);
void updateProduk(adrProduk P, infotypeProduk dataBaru);
void deleteFirstProduk(adrSeller S, adrProduk &P);
void deleteAllProduk(adrSeller S);
void deleteProdukByID(adrSeller S, string idProduk, bool &berhasil);

// Dummy & Sorting
void initDummyData(ListSeller &L);
void sortProdukBySeller(adrSeller S, int tipeSort);
void sortAllProduk(ListSeller L, int tipeSort);

#endif // MLL_H_INCLUDED