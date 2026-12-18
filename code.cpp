#include "header.h"

// Helper garis & header tabel agar seluruh kolom sejajar
void printGarisSeller() {
    cout << "+---------+--------------------+----------------------+-----------------+----------------+------------------+" << endl;
}

void printHeaderSeller() {
    printGarisSeller();
    cout << "| " << left << setw(7)  << "ID"
         << " | " << left << setw(18) << "Nama Seller"
         << " | " << left << setw(20) << "Nama Toko"
         << " | " << left << setw(15) << "Kategori"
         << " | " << left << setw(14) << "No. Telepon"
         << " | " << left << setw(16) << "Alamat" << " |" << endl;
    printGarisSeller();
}

void printGarisProduk() {
    cout << "+---------+------------------------------+-----------------+----------------+--------+----------------------+" << endl;
}

void printHeaderProduk() {
    printGarisProduk();
    cout << "| " << left << setw(7)  << "ID"
         << " | " << left << setw(28) << "Nama Produk"
         << " | " << left << setw(15) << "Kategori"
         << " | " << left << setw(14) << "Harga"
         << " | " << left << setw(6)  << "Stok"
         << " | " << left << setw(20) << "Toko" << " |" << endl;
    printGarisProduk();
}

// ==================== MANAJEMEN KATEGORI ====================
void tambahKategoriUnik(DaftarKategori &K, string namaKategori) {
    bool sudahAda = false;

    for (int i = 0; i < K.jumlah; i++) {
        if (K.nama[i] == namaKategori) {
            sudahAda = true;
        }
    }

    if (!sudahAda && K.jumlah < 100) {
        K.nama[K.jumlah] = namaKategori;
        K.jumlah++;
    }
}


void initKategori(DaftarKategori &katSeller, DaftarKategori &katProduk, ListSeller L) {
    katSeller.jumlah = 0;
    katProduk.jumlah = 0;

    adrSeller S = L.first;
    while (S != nullptr) {
        tambahKategoriUnik(katSeller, S->info.kategori);
        adrProduk P = S->firstProduk;
        while (P != nullptr) {
            tambahKategoriUnik(katProduk, P->info.kategori);
            P = P->next;
        }
        S = S->next;
    }
}

// ==================== PRIMITIF SELLER (MLL) ====================
void createListSeller(ListSeller &L) {
    L.first = nullptr;
}

adrSeller alokasiSeller(infotypeSeller x) {
    adrSeller P = new elmSeller;
    P->info = x;
    P->next = nullptr;
    P->firstProduk = nullptr;
    return P;
}

adrProduk alokasiProduk(infotypeProduk x) {
    adrProduk P = new elmProduk;
    P->info = x;
    P->next = nullptr;
    return P;
}

void insertLastSeller(ListSeller &L, adrSeller P) {
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrSeller Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrSeller findSeller(ListSeller L, string idSeller) {
    adrSeller P = L.first;
    adrSeller hasil = nullptr;
    while (P != nullptr && hasil == nullptr) {
        if (P->info.idSeller == idSeller) {
            hasil = P;
        } else {
            P = P->next;
        }
    }
    return hasil;
}

adrSeller findSellerByNama(ListSeller L, string nama) {
    adrSeller P = L.first;
    adrSeller hasil = nullptr;
    while (P != nullptr && hasil == nullptr) {
        if (P->info.namaSeller == nama || P->info.namaToko == nama) {
            hasil = P;
        } else {
            P = P->next;
        }
    }
    return hasil;
}

void showAllIDSeller(ListSeller L) {
    cout << "\n--- Daftar ID Seller yang Sudah Terdaftar ---" << endl;
    if (L.first == nullptr) {
        cout << "(Belum ada seller terdaftar)" << endl;
        return;
    }

    string garis = "+----------------------------+----------------------------+----------------------------+";
    cout << garis << endl;

    adrSeller P = L.first;
    int hitung = 0;
    while (P != nullptr) {
        string label = P->info.idSeller + " (" + P->info.namaToko + ")";
        cout << "| " << left << setw(26) << label << " ";
        hitung++;
        if (hitung % 3 == 0) {
            cout << "|" << endl;
        }
        P = P->next;
    }

    if (hitung % 3 != 0) {
        int sisa = 3 - (hitung % 3);
        for (int i = 0; i < sisa; i++) {
            cout << "| " << left << setw(26) << "" << " ";
        }
        cout << "|" << endl;
    }
    cout << garis << endl;
}

void showAllSeller(ListSeller L) {
    if (L.first == nullptr) {
        cout << "Belum ada data seller yang tersimpan." << endl;
    } else {
        printHeaderSeller();
        adrSeller P = L.first;
        while (P != nullptr) {
            cout << "| " << left << setw(7)  << P->info.idSeller
                 << " | " << left << setw(18) << P->info.namaSeller
                 << " | " << left << setw(20) << P->info.namaToko
                 << " | " << left << setw(15) << P->info.kategori
                 << " | " << left << setw(14) << P->info.noTelp
                 << " | " << left << setw(16) << P->info.alamat << " |" << endl;
            P = P->next;
        }
        printGarisSeller();
    }
}

void showSellerByKategori(ListSeller L, string kategori) {
    adrSeller P = L.first;
    bool ditemukan = false;

    printHeaderSeller();
    while (P != nullptr) {
        if (P->info.kategori == kategori) {
            cout << "| " << left << setw(7)  << P->info.idSeller
                 << " | " << left << setw(18) << P->info.namaSeller
                 << " | " << left << setw(20) << P->info.namaToko
                 << " | " << left << setw(15) << P->info.kategori
                 << " | " << left << setw(14) << P->info.noTelp
                 << " | " << left << setw(16) << P->info.alamat << " |" << endl;
            ditemukan = true;
        }
        P = P->next;
    }
    printGarisSeller();

    if (!ditemukan) {
        cout << "[Info] Tidak ada seller dengan kategori '" << kategori << "'." << endl;
    }
}

void deleteAllProduk(adrSeller S) {
    adrProduk temp;
    while (S->firstProduk != nullptr) {
        deleteFirstProduk(S, temp);
        delete temp;
    }
}

void deleteFirstSeller(ListSeller &L, adrSeller &P) {
    if (L.first != nullptr) {
        P = L.first;
        deleteAllProduk(P);
        L.first = P->next;
        P->next = nullptr;
    } else {
        P = nullptr;
    }
}

void deleteSellerByID(ListSeller &L, string idSeller, bool &berhasil) {
    berhasil = false;
    if (L.first != nullptr) {
        adrSeller hapus = nullptr;
        if (L.first->info.idSeller == idSeller) {
            deleteFirstSeller(L, hapus);
            delete hapus;
            berhasil = true;
        } else {
            adrSeller prev = L.first;
            adrSeller curr = L.first->next;
            while (curr != nullptr && !berhasil) {
                if (curr->info.idSeller == idSeller) {
                    deleteAllProduk(curr);
                    prev->next = curr->next;
                    curr->next = nullptr;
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

// ==================== PRIMITIF PRODUK (MLL) ====================
void insertFirstProduk(adrSeller S, adrProduk P) {
    if (S != nullptr) {
        P->next = S->firstProduk;
        S->firstProduk = P;
    }
}

adrProduk findProduk(ListSeller L, string idProduk, adrSeller &pemilik) {
    adrSeller S = L.first;
    adrProduk hasil = nullptr;
    pemilik = nullptr;

    while (S != nullptr && hasil == nullptr) {
        adrProduk P = S->firstProduk;
        while (P != nullptr && hasil == nullptr) {
            if (P->info.idProduk == idProduk) {
                hasil = P;
                pemilik = S;
            } else {
                P = P->next;
            }
        }
        if (hasil == nullptr) {
            S = S->next;
        }
    }
    return hasil;
}

adrProduk findProdukByNama(ListSeller L, string namaProduk, adrSeller &pemilik) {
    adrSeller S = L.first;
    adrProduk hasil = nullptr;
    pemilik = nullptr;

    while (S != nullptr && hasil == nullptr) {
        adrProduk P = S->firstProduk;
        while (P != nullptr && hasil == nullptr) {
            if (P->info.namaProduk == namaProduk) {
                hasil = P;
                pemilik = S;
            } else {
                P = P->next;
            }
        }
        if (hasil == nullptr) {
            S = S->next;
        }
    }
    return hasil;
}

adrProduk findProdukInSeller(adrSeller S, string idProduk) {
    adrProduk hasil = nullptr;
    if (S != nullptr) {
        adrProduk P = S->firstProduk;
        while (P != nullptr && hasil == nullptr) {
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
    if (S != nullptr) {
        cout << "\nToko: " << S->info.namaToko << " (" << S->info.idSeller << ") | Kategori Seller: " << S->info.kategori << endl;
        if (S->firstProduk == nullptr) {
            cout << "  -> Seller ini belum memiliki produk." << endl;
        } else {
            printHeaderProduk();
            adrProduk P = S->firstProduk;
            while (P != nullptr) {
                string hargaStr = "Rp" + to_string(P->info.harga);
                cout << "| " << left << setw(7)  << P->info.idProduk
                     << " | " << left << setw(28) << P->info.namaProduk
                     << " | " << left << setw(15) << P->info.kategori
                     << " | " << left << setw(14) << hargaStr
                     << " | " << left << setw(6)  << P->info.stok
                     << " | " << left << setw(20) << S->info.namaToko << " |" << endl;
                P = P->next;
            }
            printGarisProduk();
        }
    }
}

void showAllProduk(ListSeller L) {
    adrSeller S = L.first;
    bool adaProduk = false;

    printHeaderProduk();
    while (S != nullptr) {
        adrProduk P = S->firstProduk;
        while (P != nullptr) {
            string hargaStr = "Rp" + to_string(P->info.harga);
            cout << "| " << left << setw(7)  << P->info.idProduk
                 << " | " << left << setw(28) << P->info.namaProduk
                 << " | " << left << setw(15) << P->info.kategori
                 << " | " << left << setw(14) << hargaStr
                 << " | " << left << setw(6)  << P->info.stok
                 << " | " << left << setw(20) << S->info.namaToko << " |" << endl;
            adaProduk = true;
            P = P->next;
        }
        S = S->next;
    }
    printGarisProduk();

    if (!adaProduk) {
        cout << "[Info] Belum ada produk yang tersimpan." << endl;
    }
}

void showProdukByKategoriSeller(ListSeller L, string kategoriSeller) {
    adrSeller S = L.first;
    bool ditemukan = false;

    printHeaderProduk();
    while (S != nullptr) {
        if (S->info.kategori == kategoriSeller) {
            adrProduk P = S->firstProduk;
            while (P != nullptr) {
                string hargaStr = "Rp" + to_string(P->info.harga);
                cout << "| " << left << setw(7)  << P->info.idProduk
                     << " | " << left << setw(28) << P->info.namaProduk
                     << " | " << left << setw(15) << P->info.kategori
                     << " | " << left << setw(14) << hargaStr
                     << " | " << left << setw(6)  << P->info.stok
                     << " | " << left << setw(20) << S->info.namaToko << " |" << endl;
                ditemukan = true;
                P = P->next;
            }
        }
        S = S->next;
    }
    printGarisProduk();

    if (!ditemukan) {
        cout << "[Info] Tidak ditemukan produk untuk kategori seller '" << kategoriSeller << "'." << endl;
    }
}

void showProdukByKategoriProduk(ListSeller L, string kategoriProduk) {
    adrSeller S = L.first;
    bool ditemukan = false;

    printHeaderProduk();
    while (S != nullptr) {
        adrProduk P = S->firstProduk;
        while (P != nullptr) {
            if (P->info.kategori == kategoriProduk) {
                string hargaStr = "Rp" + to_string(P->info.harga);
                cout << "| " << left << setw(7)  << P->info.idProduk
                     << " | " << left << setw(28) << P->info.namaProduk
                     << " | " << left << setw(15) << P->info.kategori
                     << " | " << left << setw(14) << hargaStr
                     << " | " << left << setw(6)  << P->info.stok
                     << " | " << left << setw(20) << S->info.namaToko << " |" << endl;
                ditemukan = true;
            }
            P = P->next;
        }
        S = S->next;
    }
    printGarisProduk();

    if (!ditemukan) {
        cout << "[Info] Tidak ditemukan produk dengan kategori '" << kategoriProduk << "'." << endl;
    }
}

void cariProdukByKategoriDanHarga(ListSeller L, string kategori, int minHarga, int maxHarga) {
    adrSeller S = L.first;
    bool ditemukan = false;

    cout << "\n--- Hasil Pencarian (Kategori: " << kategori << " | Rp" << minHarga << " - Rp" << maxHarga << ") ---" << endl;
    printHeaderProduk();
    while (S != nullptr) {
        adrProduk P = S->firstProduk;
        while (P != nullptr) {
            if (P->info.kategori == kategori && P->info.harga >= minHarga && P->info.harga <= maxHarga) {
                string hargaStr = "Rp" + to_string(P->info.harga);
                cout << "| " << left << setw(7)  << P->info.idProduk
                     << " | " << left << setw(28) << P->info.namaProduk
                     << " | " << left << setw(15) << P->info.kategori
                     << " | " << left << setw(14) << hargaStr
                     << " | " << left << setw(6)  << P->info.stok
                     << " | " << left << setw(20) << S->info.namaToko << " |" << endl;
                ditemukan = true;
            }
            P = P->next;
        }
        S = S->next;
    }
    printGarisProduk();

    if (!ditemukan) {
        cout << "[Info] Tidak ada produk yang sesuai dengan kriteria tersebut." << endl;
    }
}

void updateProduk(adrProduk P, infotypeProduk dataBaru) {
    if (P != nullptr) {
        P->info.namaProduk = dataBaru.namaProduk;
        P->info.harga = dataBaru.harga;
        P->info.stok = dataBaru.stok;
        P->info.kategori = dataBaru.kategori;
    }
}

void deleteFirstProduk(adrSeller S, adrProduk &P) {
    if (S != nullptr && S->firstProduk != nullptr) {
        P = S->firstProduk;
        S->firstProduk = P->next;
        P->next = nullptr;
    } else {
        P = nullptr;
    }
}

void deleteProdukByID(adrSeller S, string idProduk, bool &berhasil) {
    berhasil = false;
    if (S != nullptr && S->firstProduk != nullptr) {
        adrProduk hapus = nullptr;
        if (S->firstProduk->info.idProduk == idProduk) {
            deleteFirstProduk(S, hapus);
            delete hapus;
            berhasil = true;
        } else {
            adrProduk prev = S->firstProduk;
            adrProduk curr = S->firstProduk->next;
            while (curr != nullptr && !berhasil) {
                if (curr->info.idProduk == idProduk) {
                    prev->next = curr->next;
                    curr->next = nullptr;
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

// ==================== DUMMY DATA ====================
void initDummyData(ListSeller &L) {
    infotypeSeller dataSeller;
    infotypeProduk dataProduk;
    adrSeller S;

    dataSeller = {"SLR01", "Budi_Santoso", "Budi_Elektronik", "081211110001", "Bandung", "Elektronik"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR02", "Siti_Aminah", "Aminah_Fashion", "081211110002", "Jakarta", "Fashion"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR03", "Andi_Wijaya", "Wijaya_Sport", "081211110003", "Surabaya", "Olahraga"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR04", "Dedi_Kurniawan", "Dedi_Gadget", "081211110004", "Medan", "Elektronik"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR05", "Maya_Sari", "Maya_Kosmetik", "081211110005", "Semarang", "Kecantikan"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR06", "Rizky_Pratama", "Pratama_Komputer", "081211110006", "Makassar", "Elektronik"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR07", "Nurul_Hidayah", "Nurul_Hijab", "081211110007", "Malang", "Fashion"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR08", "Agus_Setiawan", "Setiawan_Otomotif", "081211110008", "Denpasar", "Otomotif"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR09", "Dewi_Lestari", "Lestari_Home", "081211110009", "Palembang", "RumahTangga"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR10", "Eko_Saputra", "Eko_Outdoor", "081211110010", "Solo", "Olahraga"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR11", "Wulan_Dari", "Wulan_Skincare", "081211110011", "Padang", "Kecantikan"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR12", "Ilham_Maulana", "Maulana_Sepatu", "081211110012", "Pekanbaru", "Fashion"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR13", "Ratna_Sari", "Ratna_Dapur", "081211110013", "Lampung", "RumahTangga"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR14", "Fitriani", "Fitri_Bakery", "081211110014", "Bekasi", "Makanan"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR15", "Doni_Prabowo", "Doni_Gym", "081211110015", "Bogor", "Olahraga"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR16", "Bella_Shofie", "Bella_Beauty", "081211110016", "Depok", "Kecantikan"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR17", "Hendra_Motor", "Hendra_Garage", "081211110017", "Tangerang", "Otomotif"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR18", "Rudi_Sparepart", "Rudi_Otoparts", "081211110018", "Cirebon", "Otomotif"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR19", "Intan_Permata", "Intan_Living", "081211110019", "Yogyakarta", "RumahTangga"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR20", "Chef_Juna", "Juna_Snack", "081211110020", "Bandung", "Makanan"};
    insertLastSeller(L, alokasiSeller(dataSeller));
    dataSeller = {"SLR21", "Sari_Kuliner", "Sari_Catering", "081211110021", "Surabaya", "Makanan"};
    insertLastSeller(L, alokasiSeller(dataSeller));

    S = findSeller(L, "SLR01");
    if (S != nullptr) {
        dataProduk = {"PRD01", "Laptop_Gaming_ASUS_TUF", 14500000, 5, "Elektronik"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD02", "Mouse_Wireless_Logitech", 250000, 20, "Aksesoris"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD03", "Keyboard_Mechanical_RGB", 650000, 12, "Aksesoris"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR04");
    if (S != nullptr) {
        dataProduk = {"PRD04", "Smartphone_Android_5G", 4200000, 9, "Elektronik"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD05", "Powerbank_20000mAh", 320000, 35, "Aksesoris"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR06");
    if (S != nullptr) {
        dataProduk = {"PRD06", "Monitor_IPS_24_Inch", 2100000, 7, "Elektronik"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD07", "SSD_NVMe_1TB_Gen4", 1150000, 16, "Komputer"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD08", "RAM_DDR4_16GB", 620000, 20, "Komputer"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD09", "Processor_Ryzen_7", 3500000, 8, "Komputer"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR02");
    if (S != nullptr) {
        dataProduk = {"PRD10", "Kemeja_Flanel_Pria", 175000, 30, "Pakaian"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD11", "Celana_Cargo_Hitam", 220000, 15, "Pakaian"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD12", "Jaket_Denim_Oversize", 310000, 10, "Pakaian"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR07");
    if (S != nullptr) {
        dataProduk = {"PRD13", "Pashmina_Ceruty", 45000, 60, "Pakaian"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD14", "Gamis_Syari_Polos", 240000, 15, "Pakaian"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR12");
    if (S != nullptr) {
        dataProduk = {"PRD15", "Sneakers_Kanvas_Putih", 260000, 18, "Sepatu"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD16", "Sepatu_Pantofel_Kulit", 390000, 12, "Sepatu"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD17", "Sandal_Gunung_Webbing", 135000, 29, "Sepatu"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR03");
    if (S != nullptr) {
        dataProduk = {"PRD18", "Sepatu_Lari_Running_Pro", 850000, 8, "Olahraga"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD19", "Raket_Badminton_Carbon", 450000, 14, "Olahraga"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR10");
    if (S != nullptr) {
        dataProduk = {"PRD20", "Tenda_Camping_4_Orang", 680000, 8, "Olahraga"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD21", "Tas_Gunung_Carrier_60L", 520000, 12, "Olahraga"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR15");
    if (S != nullptr) {
        dataProduk = {"PRD22", "Dumbbell_Set_20kg", 480000, 15, "Olahraga"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD23", "Matras_Yoga_Anti_Slip", 150000, 25, "Olahraga"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR05");
    if (S != nullptr) {
        dataProduk = {"PRD24", "Lipstik_Matte_Tahan_Lama", 85000, 45, "Kecantikan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD25", "Bedak_Tabur_Translucent", 115000, 30, "Kecantikan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR11");
    if (S != nullptr) {
        dataProduk = {"PRD26", "Facial_Wash_Oil_Control", 42000, 50, "Kecantikan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD27", "Serum_Niacinamide_5%", 98000, 33, "Kecantikan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR16");
    if (S != nullptr) {
        dataProduk = {"PRD28", "Sunscreen_SPF_50", 78000, 40, "Kecantikan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD29", "Moisturizer_Ceramide", 110000, 25, "Kecantikan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR08");
    if (S != nullptr) {
        dataProduk = {"PRD30", "Oli_Mesin_Sintetik_1L", 75000, 40, "Otomotif"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD31", "Helm_Full_Face_SNI", 550000, 11, "Otomotif"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR17");
    if (S != nullptr) {
        dataProduk = {"PRD32", "Sarung_Tangan_Touring", 95000, 25, "Otomotif"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR18");
    if (S != nullptr) {
        dataProduk = {"PRD33", "Kampas_Rem_Cakram", 65000, 30, "Otomotif"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR09");
    if (S != nullptr) {
        dataProduk = {"PRD34", "Sprei_Katun_Jepang", 185000, 19, "RumahTangga"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD35", "Lampu_Tidur_LED", 60000, 32, "RumahTangga"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR13");
    if (S != nullptr) {
        dataProduk = {"PRD36", "Wajan_Teflon_28cm", 145000, 21, "RumahTangga"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR19");
    if (S != nullptr) {
        dataProduk = {"PRD37", "Rak_Sepatu_Susun_5", 130000, 14, "RumahTangga"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR14");
    if (S != nullptr) {
        dataProduk = {"PRD38", "Brownies_Panggang_Coklat", 65000, 20, "Makanan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
        dataProduk = {"PRD39", "Kue_Kering_Nastar", 85000, 25, "Makanan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR20");
    if (S != nullptr) {
        dataProduk = {"PRD40", "Keripik_Singkong_Balado", 35000, 50, "Makanan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
    S = findSeller(L, "SLR21");
    if (S != nullptr) {
        dataProduk = {"PRD41", "Sambal_Roast_Beef_Botol", 55000, 30, "Makanan"};
        insertFirstProduk(S, alokasiProduk(dataProduk));
    }
}

// ==================== IMPLEMENTASI BST ====================
void createBST(BinTree &root) {
    root = nullptr;
}

adrBST createNodeBST(adrProduk P, adrSeller S) {
    adrBST node = new NodeBST;
    node->produk = P;
    node->pemilik = S;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

// Key utama: harga, tie-breaker: idProduk agar harga yang sama tetap masuk ke BST
bool lebihKecil(int hargaA, string idA, int hargaB, string idB) {
    if (hargaA != hargaB) {
        return hargaA < hargaB;
    }
    return idA < idB;
}

void insertBST(BinTree &root, adrProduk P, adrSeller S) {
    if (P == nullptr || S == nullptr) return;

    if (root == nullptr) {
        root = createNodeBST(P, S);
    } else if (lebihKecil(P->info.harga, P->info.idProduk,
                          root->produk->info.harga, root->produk->info.idProduk)) {
        insertBST(root->left, P, S);
    } else if (lebihKecil(root->produk->info.harga, root->produk->info.idProduk,
                          P->info.harga, P->info.idProduk)) {
        insertBST(root->right, P, S);
    } else {
        cout << "duplicate" << endl;
    }
}

adrBST findMinBST(BinTree root) {
    adrBST curr = root;
    while (curr != nullptr && curr->left != nullptr) {
        curr = curr->left;
    }
    return curr;
}

BinTree deleteBST(BinTree root, int harga, string idProduk) {
    if (root != nullptr) {
        // FIND Phase
        if (lebihKecil(harga, idProduk, root->produk->info.harga, root->produk->info.idProduk)) {
            root->left = deleteBST(root->left, harga, idProduk);
        } else if (lebihKecil(root->produk->info.harga, root->produk->info.idProduk, harga, idProduk)) {
            root->right = deleteBST(root->right, harga, idProduk);
        } else {
            // REPLACE Phase
            if (root->left == nullptr && root->right == nullptr) {
                // Case 1: leaf
                delete root;
                root = nullptr;
            } else if (root->right == nullptr) {
                // Case 2: punya left subtree saja
                adrBST temp = root;
                root = root->left;
                delete temp;
            } else if (root->left == nullptr) {
                // Case 3: punya right subtree saja
                adrBST temp = root;
                root = root->right;
                delete temp;
            } else {
                // Case 4: punya left dan right subtree (inorder successor)
                adrBST temp = findMinBST(root->right);
                root->produk = temp->produk;
                root->pemilik = temp->pemilik;
                root->right = deleteBST(root->right,
                                        temp->produk->info.harga,
                                        temp->produk->info.idProduk);
            }
        }
    }
    return root;
}

void deleteProdukSellerFromBST(BinTree &root, adrSeller S) {
    if (S == nullptr) return;
    adrProduk P = S->firstProduk;
    while (P != nullptr) {
        root = deleteBST(root, P->info.harga, P->info.idProduk);
        P = P->next;
    }
}

void buildBSTFromMLL(BinTree &root, ListSeller L) {
    adrSeller S = L.first;
    while (S != nullptr) {
        adrProduk P = S->firstProduk;
        while (P != nullptr) {
            insertBST(root, P, S);
            P = P->next;
        }
        S = S->next;
    }
}

void printRowProdukBST(adrBST node) {
    string hargaStr = "Rp" + to_string(node->produk->info.harga);
    cout << "| " << left << setw(7)  << node->produk->info.idProduk
         << " | " << left << setw(28) << node->produk->info.namaProduk
         << " | " << left << setw(15) << node->produk->info.kategori
         << " | " << left << setw(14) << hargaStr
         << " | " << left << setw(6)  << node->produk->info.stok
         << " | " << left << setw(20) << node->pemilik->info.namaToko << " |" << endl;
}

void tampilPreOrder(BinTree root) {
    if (root != nullptr) {
        printRowProdukBST(root);
        tampilPreOrder(root->left);
        tampilPreOrder(root->right);
    }
}

void tampilInOrder(BinTree root) {
    if (root != nullptr) {
        tampilInOrder(root->left);
        printRowProdukBST(root);
        tampilInOrder(root->right);
    }
}

void tampilPostOrder(BinTree root) {
    if (root != nullptr) {
        tampilPostOrder(root->left);
        tampilPostOrder(root->right);
        printRowProdukBST(root);
    }
}

void showBSTPreOrder(BinTree root) {
    if (root == nullptr) {
        cout << "[Info] Belum ada produk di dalam BST." << endl;
        return;
    }
    cout << "\n--- Tampilkan Seller (Preorder) ---" << endl;
    printHeaderProduk();
    tampilPreOrder(root);
    printGarisProduk();
}

void showBSTPostOrder(BinTree root) {
    if (root == nullptr) {
        cout << "[Info] Belum ada produk di dalam BST." << endl;
        return;
    }
    cout << "\n--- Tampilkan Seller (Postorder) ---" << endl;
    printHeaderProduk();
    tampilPostOrder(root);
    printGarisProduk();
}

void showBSTInOrder(BinTree root) {
    if (root == nullptr) {
        cout << "[Info] Belum ada produk di dalam BST." << endl;
        return;
    }
    cout << "\n--- Urutkan Harga Termurah ke Termahal (Inorder) ---" << endl;
    printHeaderProduk();
    tampilInOrder(root);
    printGarisProduk();
}
