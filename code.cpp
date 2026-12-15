#include "header.h"

void createListSeller(ListSeller &L) {
    L.first = NULL;
}

adrSeller alokasiSeller(infotypeSeller x) {
    adrSeller P = new elmSeller;
    P->info = x;
    P->next = NULL;
    P->firstProduk = NULL;
    return P;
}

adrProduk alokasiProduk(infotypeProduk x) {
    adrProduk P = new elmProduk;
    P->info = x;
    P->next = NULL;
    return P;
}

void insertLastSeller(ListSeller &L, adrSeller P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrSeller Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrSeller findSeller(ListSeller L, string idSeller) {
    adrSeller P = L.first;
    adrSeller hasil = NULL;
    while (P != NULL && hasil == NULL) {
        if (P->info.idSeller == idSeller) {
            hasil = P;
        } else {
            P = P->next;
        }
    }
    return hasil;
}

void showAllSeller(ListSeller L) {
    if (L.first == NULL) {
        cout << "Belum ada data seller yang tersimpan." << endl;
    } else {
        adrSeller P = L.first;
        int nomor = 1;
        while (P != NULL) {
            cout << "========================================" << endl;
            cout << "Seller #" << nomor << endl;
            cout << "ID Seller   : " << P->info.idSeller << endl;
            cout << "Nama Seller : " << P->info.namaSeller << endl;
            cout << "Nama Toko   : " << P->info.namaToko << endl;
            cout << "Kategori    : " << P->info.kategori << endl;
            cout << "No. Telepon : " << P->info.noTelp << endl;
            cout << "Alamat      : " << P->info.alamat << endl;
            P = P->next;
            nomor++;
        }
        cout << "========================================" << endl;
    }
}

void showSellerByKategori(ListSeller L, string kategori) {
    adrSeller P = L.first;
    int nomor = 1;
    bool ditemukan = false;

    while (P != NULL) {
        if (P->info.kategori == kategori) {
            cout << "========================================" << endl;
            cout << "Seller #" << nomor << endl;
            cout << "ID Seller   : " << P->info.idSeller << endl;
            cout << "Nama Seller : " << P->info.namaSeller << endl;
            cout << "Nama Toko   : " << P->info.namaToko << endl;
            cout << "Kategori    : " << P->info.kategori << endl;
            cout << "No. Telepon : " << P->info.noTelp << endl;
            cout << "Alamat      : " << P->info.alamat << endl;
            nomor++;
            ditemukan = true;
        }
        P = P->next;
    }
    if (!ditemukan) {
        cout << "[Info] Tidak ada seller dengan kategori '" << kategori << "'." << endl;
    } else {
        cout << "========================================" << endl;
    }
}

void deleteAllProduk(adrSeller S) {
    adrProduk temp;
    while (S->firstProduk != NULL) {
        deleteFirstProduk(S, temp);
        delete temp;
    }
}

void deleteFirstSeller(ListSeller &L, adrSeller &P) {
    if (L.first != NULL) {
        P = L.first;
        deleteAllProduk(P);
        L.first = P->next;
        P->next = NULL;
    } else {
        P = NULL;
    }
}

void deleteLastSeller(ListSeller &L, adrSeller &P) {
    if (L.first != NULL) {
        if (L.first->next == NULL) {
            P = L.first;
            deleteAllProduk(P);
            L.first = NULL;
        } else {
            adrSeller Q = L.first;
            while (Q->next->next != NULL) {
                Q = Q->next;
            }
            P = Q->next;
            deleteAllProduk(P);
            Q->next = NULL;
        }
    } else {
        P = NULL;
    }
}

void deleteSellerByID(ListSeller &L, string idSeller, bool &berhasil) {
    berhasil = false;
    if (L.first != NULL) {
        adrSeller hapus = NULL;
        if (L.first->info.idSeller == idSeller) {
            deleteFirstSeller(L, hapus);
            delete hapus;
            berhasil = true;
        } else {
            adrSeller prev = L.first;
            adrSeller curr = L.first->next;
            while (curr != NULL && !berhasil) {
                if (curr->info.idSeller == idSeller) {
                    deleteAllProduk(curr);
                    prev->next = curr->next;
                    curr->next = NULL;
                    delete curr;
                    berhasil = true;
                } else {
                    prev = curr;
                    curr = curr->next;
                }
            }
        }
    }
}

void insertFirstProduk(adrSeller S, adrProduk P) {
    if (S != NULL) {
        P->next = S->firstProduk;
        S->firstProduk = P;
    }
}

adrProduk findProduk(ListSeller L, string idProduk, adrSeller &pemilik) {
    adrSeller S = L.first;
    adrProduk hasil = NULL;
    pemilik = NULL;

    while (S != NULL && hasil == NULL) {
        adrProduk P = S->firstProduk;
        while (P != NULL && hasil == NULL) {
            if (P->info.idProduk == idProduk) {
                hasil = P;
                pemilik = S;
            } else {
                P = P->next;
            }
        }
        if (hasil == NULL) {
            S = S->next;
        }
    }
    return hasil;
}

adrProduk findProdukInSeller(adrSeller S, string idProduk) {
    adrProduk hasil = NULL;
    if (S != NULL) {
        adrProduk P = S->firstProduk;
        while (P != NULL && hasil == NULL) {
            if (P->info.idProduk == idProduk) {
                hasil = P;
            } else {
                P = P->next;
            }
        }
    }
    return hasil;
}

void showProdukBySeller(adrSeller S) {
    if (S != NULL) {
        cout << "Toko: " << S->info.namaToko << " (" << S->info.idSeller << ") | Kategori: " << S->info.kategori << endl;
        if (S->firstProduk == NULL) {
            cout << "  -> Seller ini belum memiliki produk." << endl;
        } else {
            adrProduk P = S->firstProduk;
            int nomor = 1;
            while (P != NULL) {
                cout << "  " << nomor << ". [" << P->info.idProduk << "] " << P->info.namaProduk << endl;
                cout << "     Kategori : " << P->info.kategori
                     << " | Harga: Rp" << P->info.harga
                     << " | Stok: " << P->info.stok << endl;
                P = P->next;
                nomor++;
            }
        }
    }
}

void showAllProduk(ListSeller L) {
    adrSeller S = L.first;
    int nomor = 1;
    bool adaProduk = false;

    while (S != NULL) {
        adrProduk P = S->firstProduk;
        while (P != NULL) {
            cout << nomor << ". [" << P->info.idProduk << "] " << P->info.namaProduk
                 << " (Toko: " << S->info.namaToko << ")" << endl;
            cout << "   Kategori : " << P->info.kategori
                 << " | Harga: Rp" << P->info.harga
                 << " | Stok: " << P->info.stok << endl;
            nomor++;
            adaProduk = true;
            P = P->next;
        }
        S = S->next;
    }

    if (!adaProduk) {
        cout << "[Info] Belum ada produk yang tersimpan." << endl;
    }
}

void showProdukByKategoriSeller(ListSeller L, string kategoriSeller) {
    adrSeller S = L.first;
    int nomor = 1;
    bool ditemukan = false;

    while (S != NULL) {
        if (S->info.kategori == kategoriSeller) {
            adrProduk P = S->firstProduk;
            while (P != NULL) {
                cout << nomor << ". [" << P->info.idProduk << "] " << P->info.namaProduk
                     << " (Toko: " << S->info.namaToko << " - " << S->info.kategori << ")" << endl;
                cout << "   Kategori Produk: " << P->info.kategori
                     << " | Harga: Rp" << P->info.harga
                     << " | Stok: " << P->info.stok << endl;
                nomor++;
                ditemukan = true;
                P = P->next;
            }
        }
        S = S->next;
    }

    if (!ditemukan) {
        cout << "[Info] Tidak ditemukan produk untuk kategori seller '" << kategoriSeller << "'." << endl;
    }
}

void showProdukByKategoriProduk(ListSeller L, string kategoriProduk) {
    adrSeller S = L.first;
    int nomor = 1;
    bool ditemukan = false;

    while (S != NULL) {
        adrProduk P = S->firstProduk;
        while (P != NULL) {
            if (P->info.kategori == kategoriProduk) {
                cout << nomor << ". [" << P->info.idProduk << "] " << P->info.namaProduk
                     << " (Toko: " << S->info.namaToko << ")" << endl;
                cout << "   Kategori : " << P->info.kategori
                     << " | Harga: Rp" << P->info.harga
                     << " | Stok: " << P->info.stok << endl;
                nomor++;
                ditemukan = true;
            }
            P = P->next;
        }
        S = S->next;
    }

    if (!ditemukan) {
        cout << "[Info] Tidak ditemukan produk dengan kategori '" << kategoriProduk << "'." << endl;
    }
}

void cariProdukByKategoriDanHarga(ListSeller L, string kategori, int minHarga, int maxHarga) {
    adrSeller S = L.first;
    int nomor = 1;
    bool ditemukan = false;

    cout << "\n--- Hasil Pencarian (Kategori: " << kategori << " | Rp" << minHarga << " - Rp" << maxHarga << ") ---" << endl;
    while (S != NULL) {
        adrProduk P = S->firstProduk;
        while (P != NULL) {
            if (P->info.kategori == kategori && P->info.harga >= minHarga && P->info.harga <= maxHarga) {
                cout << nomor << ". [" << P->info.idProduk << "] " << P->info.namaProduk
                     << " (Toko: " << S->info.namaToko << ")" << endl;
                cout << "   Kategori : " << P->info.kategori
                     << " | Harga: Rp" << P->info.harga
                     << " | Stok: " << P->info.stok << endl;
                nomor++;
                ditemukan = true;
            }
            P = P->next;
        }
        S = S->next;
    }

    if (!ditemukan) {
        cout << "[Info] Tidak ada produk yang sesuai dengan kriteria tersebut." << endl;
    }
}

void updateProduk(adrProduk P, infotypeProduk dataBaru) {
    if (P != NULL) {
        P->info.namaProduk = dataBaru.namaProduk;
        P->info.harga = dataBaru.harga;
        P->info.stok = dataBaru.stok;
        P->info.kategori = dataBaru.kategori;
    }
}

void deleteFirstProduk(adrSeller S, adrProduk &P) {
    if (S != NULL && S->firstProduk != NULL) {
        P = S->firstProduk;
        S->firstProduk = P->next;
        P->next = NULL;
    } else {
        P = NULL;
    }
}

void deleteLastProduk(adrSeller S, adrProduk &P) {
    if (S != NULL && S->firstProduk != NULL) {
        if (S->firstProduk->next == NULL) {
            P = S->firstProduk;
            S->firstProduk = NULL;
        } else {
            adrProduk Q = S->firstProduk;
            while (Q->next->next != NULL) {
                Q = Q->next;
            }
            P = Q->next;
            Q->next = NULL;
        }
    } else {
        P = NULL;
    }
}

void deleteProdukByID(adrSeller S, string idProduk, bool &berhasil) {
    berhasil = false;
    if (S != NULL && S->firstProduk != NULL) {
        adrProduk hapus = NULL;
        if (S->firstProduk->info.idProduk == idProduk) {
            deleteFirstProduk(S, hapus);
            delete hapus;
            berhasil = true;
        } else {
            adrProduk prev = S->firstProduk;
            adrProduk curr = S->firstProduk->next;
            while (curr != NULL && !berhasil) {
                if (curr->info.idProduk == idProduk) {
                    prev->next = curr->next;
                    curr->next = NULL;
                    delete curr;
                    berhasil = true;
                } else {
                    prev = curr;
                    curr = curr->next;
                }
            }
        }
    }
}

void sortProdukBySeller(adrSeller S, int tipeSort) {
    if (S == nullptr || S->firstProduk == nullptr || S->firstProduk->next == nullptr) {
        return;
    }

    bool swapped;
    adrProduk ptr1;
    adrProduk lptr = nullptr;

    do {
        swapped = false;
        ptr1 = S->firstProduk;

        while (ptr1->next != lptr) {
            bool perluTukar = false;

            if (tipeSort == 1) {
                if (ptr1->info.harga > ptr1->next->info.harga) {
                    perluTukar = true;
                }
            } else if (tipeSort == 2) {
                if (ptr1->info.harga < ptr1->next->info.harga) {
                    perluTukar = true;
                }
            } else if (tipeSort == 3) {
                if (ptr1->info.stok < ptr1->next->info.stok) {
                    perluTukar = true;
                }
            } else if (tipeSort == 4) {
                if (ptr1->info.stok > ptr1->next->info.stok) {
                    perluTukar = true;
                }
            }

            if (perluTukar) {
                infotypeProduk temp = ptr1->info;
                ptr1->info = ptr1->next->info;
                ptr1->next->info = temp;
                swapped = true;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);
}

void sortAllProduk(ListSeller L, int tipeSort) {
    adrSeller S = L.first;
    while (S != nullptr) {
        sortProdukBySeller(S, tipeSort);
        S = S->next;
    }
}

void initDummyData(ListSeller &L) {
    infotypeSeller dataSeller;
    infotypeProduk dataProduk;
    adrSeller S;

    dataSeller = {"SLR01", "Budi Santoso", "Budi Elektronik", "081211110001", "Bandung", "Elektronik"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR02", "Siti Aminah", "Aminah Fashion", "081211110002", "Jakarta", "Fashion"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR03", "Andi Wijaya", "Wijaya Sport", "081211110003", "Surabaya", "Olahraga"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR04", "Rina Kartika", "Kartika Books", "081211110004", "Yogyakarta", "Buku"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR05", "Dedi Kurniawan", "Dedi Gadget", "081211110005", "Medan", "Elektronik"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR06", "Maya Sari", "Maya Kosmetik", "081211110006", "Semarang", "Kecantikan"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR07", "Rizky Pratama", "Pratama Komputer", "081211110007", "Makassar", "Elektronik"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR08", "Nurul Hidayah", "Nurul Hijab", "081211110008", "Malang", "Fashion"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR09", "Agus Setiawan", "Setiawan Otomotif", "081211110009", "Denpasar", "Otomotif"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR10", "Dewi Lestari", "Lestari Home", "081211110010", "Palembang", "RumahTangga"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR11", "Fajar Nugroho", "Fajar Audio", "081211110011", "Bogor", "Elektronik"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR12", "Indah Permata", "Permata Aksesoris", "081211110012", "Depok", "Fashion"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR13", "Hendra Gunawan", "Gunawan Perkakas", "081211110013", "Tangerang", "Pertukangan"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR14", "Fitriani", "Fitri Bakery", "081211110014", "Bekasi", "Makanan"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR15", "Eko Saputra", "Eko Outdoor", "081211110015", "Solo", "Olahraga"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR16", "Wulan Dari", "Wulan Skincare", "081211110016", "Padang", "Kecantikan"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR17", "Ilham Maulana", "Maulana Sepatu", "081211110017", "Pekanbaru", "Fashion"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR18", "Ratna Sari", "Ratna Dapur", "081211110018", "Bandar Lampung", "RumahTangga"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR19", "Joko Susilo", "Joko Kamera", "081211110019", "Banjarmasin", "Elektronik"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR20", "Lina Marlina", "Marlina Tas", "081211110020", "Pontianak", "Fashion"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR21", "Bayu Pamungkas", "Bayu Gaming", "081211110021", "Samarinda", "Elektronik"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR22", "Ayu Ting", "Ayu Kids", "081211110022", "Manado", "Anak"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR23", "Reza Rahadian", "Reza Jam Tangan", "081211110023", "Mataram", "Fashion"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR24", "Nadia Vega", "Nadia Petshop", "081211110024", "Batam", "Hewan"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR25", "Taufik Hidayat", "Taufik Herbal", "081211110025", "Cirebon", "Kesehatan"};
    insertLastSeller(L, alokasiSeller(dataSeller));

    S = findSeller(L, "SLR01");
    if (S != NULL) {
        dataProduk = {"PRD01", "Laptop Gaming ASUS TUF", 14500000, 5, "Elektronik"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD02", "Mouse Wireless Logitech", 250000, 20, "Aksesoris"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD03", "Keyboard Mechanical RGB", 650000, 12, "Aksesoris"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR02");
    if (S != NULL) {
        dataProduk = {"PRD04", "Kemeja Flanel Pria", 175000, 30, "Pakaian"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD05", "Celana Cargo Hitam", 220000, 15, "Pakaian"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD06", "Jaket Denim Oversize", 310000, 10, "Pakaian"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR03");
    if (S != NULL) {
        dataProduk = {"PRD07", "Sepatu Lari Running Pro", 850000, 8, "Olahraga"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD08", "Raket Badminton Carbon", 450000, 14, "Olahraga"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD09", "Matras Yoga Anti Slip", 150000, 25, "Olahraga"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR04");
    if (S != NULL) {
        dataProduk = {"PRD10", "Buku Algoritma dan Struktur Data", 120000, 40, "Buku"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD11", "Novel Fiksi Sains", 95000, 18, "Buku"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD12", "Kamus Bahasa Inggris Lengkap", 110000, 22, "Buku"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR05");
    if (S != NULL) {
        dataProduk = {"PRD13", "Smartphone Android 5G", 4200000, 9, "Gadget"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD14", "Powerbank 20000mAh Fast Charge", 320000, 35, "Aksesoris"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD15", "Kabel Data Type-C Braided", 65000, 50, "Aksesoris"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR06");
    if (S != NULL) {
        dataProduk = {"PRD16", "Lipstik Matte Tahan Lama", 85000, 45, "Kecantikan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD17", "Bedak Tabur Translucent", 115000, 30, "Kecantikan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD18", "Mascara Waterproof", 90000, 28, "Kecantikan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR07");
    if (S != NULL) {
        dataProduk = {"PRD19", "Monitor IPS 24 Inch 144Hz", 2100000, 7, "Komputer"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD20", "SSD NVMe 1TB Gen4", 1150000, 16, "Komputer"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD21", "RAM DDR4 16GB 3200MHz", 620000, 20, "Komputer"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR08");
    if (S != NULL) {
        dataProduk = {"PRD22", "Pashmina Ceruty Babydoll", 45000, 60, "FashionMuslim"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD23", "Gamis Syari Polos", 240000, 15, "FashionMuslim"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD24", "Ciput Rajut Anti Pusing", 15000, 100, "FashionMuslim"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR09");
    if (S != NULL) {
        dataProduk = {"PRD25", "Oli Mesin Sintetik 1L", 75000, 40, "Otomotif"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD26", "Helm Full Face SNI", 550000, 11, "Otomotif"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD27", "Sarung Tangan Touring", 95000, 25, "Otomotif"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR10");
    if (S != NULL) {
        dataProduk = {"PRD28", "Sprei Katun Jepang Queen", 185000, 19, "RumahTangga"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD29", "Lampu Tidur LED Minimalis", 60000, 32, "RumahTangga"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD30", "Rak Sepatu Susun 5", 130000, 14, "RumahTangga"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR11");
    if (S != NULL) {
        dataProduk = {"PRD31", "Headphone Studio Monitor", 950000, 9, "Audio"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD32", "TWS Bluetooth Noise Cancelling", 380000, 24, "Audio"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD33", "Microphone Condenser USB", 490000, 13, "Audio"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR12");
    if (S != NULL) {
        dataProduk = {"PRD34", "Kalung Titanium Anti Karat", 70000, 35, "Aksesoris"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD35", "Gelang Kulit Pria", 55000, 40, "Aksesoris"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD36", "Kacamata Anti Radiasi", 125000, 22, "Aksesoris"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR13");
    if (S != NULL) {
        dataProduk = {"PRD37", "Bor Listrik Cordless 12V", 480000, 10, "Pertukangan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD38", "Set Kunci Pas Lengkap", 210000, 17, "Pertukangan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD39", "Meteran Tukang 5 Meter", 35000, 45, "Pertukangan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR14");
    if (S != NULL) {
        dataProduk = {"PRD40", "Brownies Panggang Coklat", 65000, 20, "Makanan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD41", "Kue Kering Nastar Toples", 85000, 25, "Makanan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD42", "Roti Sobek Keju Susu", 30000, 30, "Makanan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR15");
    if (S != NULL) {
        dataProduk = {"PRD43", "Tenda Camping Kapasitas 4 Orang", 680000, 8, "Outdoor"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD44", "Tas Gunung Carrier 60L", 520000, 12, "Outdoor"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD45", "Kompor Portable Mini", 115000, 27, "Outdoor"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR16");
    if (S != NULL) {
        dataProduk = {"PRD46", "Facial Wash Oil Control", 42000, 50, "Skincare"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD47", "Serum Niacinamide 5%", 98000, 33, "Skincare"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD48", "Sunscreen SPF 50 PA++++", 78000, 40, "Skincare"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR17");
    if (S != NULL) {
        dataProduk = {"PRD49", "Sneakers Kanvas Putih", 260000, 18, "Sepatu"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD50", "Sepatu Pantofel Kulit", 390000, 12, "Sepatu"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD51", "Sandal Gunung Tali Webbing", 135000, 29, "Sepatu"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR18");
    if (S != NULL) {
        dataProduk = {"PRD52", "Wajan Teflon Anti Lengket 28cm", 145000, 21, "Dapur"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD53", "Set Pisau Dapur Stainless", 120000, 26, "Dapur"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD54", "Blender Jus Portable", 165000, 19, "Dapur"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR19");
    if (S != NULL) {
        dataProduk = {"PRD55", "Kamera Mirrorless Kit", 7800000, 4, "Fotografi"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD56", "Tripod Aluminium 150cm", 190000, 15, "Fotografi"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD57", "Memory Card SDXC 128GB", 240000, 28, "Fotografi"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR20");
    if (S != NULL) {
        dataProduk = {"PRD58", "Tas Ransel Laptop Waterproof", 230000, 22, "Tas"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD59", "Sling Bag Kanvas Kasual", 95000, 34, "Tas"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD60", "Totebag Kulit Sintetis", 140000, 20, "Tas"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR21");
    if (S != NULL) {
        dataProduk = {"PRD61", "Gamepad Wireless PC/PS", 340000, 16, "Gaming"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD62", "Mousepad Deskmat XL", 85000, 38, "Gaming"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD63", "Cooling Pad Laptop 6 Fan", 175000, 14, "Gaming"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR22");
    if (S != NULL) {
        dataProduk = {"PRD64", "Setelan Baju Tidur Anak", 65000, 42, "PakaianAnak"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD65", "Mainan Balok Susun Edukasi", 110000, 25, "Mainan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD66", "Botol Minum Anak Sedotan", 48000, 36, "PerlengkapanAnak"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR23");
    if (S != NULL) {
        dataProduk = {"PRD67", "Jam Tangan Analog Kulit", 310000, 13, "JamTangan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD68", "Smartwatch Fitness Tracker", 450000, 19, "JamTangan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD69", "Jam Tangan Digital Sport", 180000, 24, "JamTangan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR24");
    if (S != NULL) {
        dataProduk = {"PRD70", "Makanan Kucing Dry Food 1kg", 45000, 55, "Hewan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD71", "Pasir Kucing Wangi Kopi 10L", 50000, 40, "Hewan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD72", "Kandang Lipat Besi Size M", 195000, 10, "Hewan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR25");
    if (S != NULL) {
        dataProduk = {"PRD73", "Madu Hutan Murni 500ml", 110000, 28, "Kesehatan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD74", "Teh Hijau Celup Organik", 38000, 45, "Kesehatan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD75", "Minyak Kayu Putih 120ml", 42000, 50, "Kesehatan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
}
