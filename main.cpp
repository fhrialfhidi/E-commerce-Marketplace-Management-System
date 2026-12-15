#include "header.h"

int inputAngkaNonNegatif(string prompt) {
    int nilai;
    cout << prompt;
    cin >> nilai;
    while (nilai < 0) {
        cout << "[Error] Nilai tidak boleh negatif! Masukkan ulang." << endl;
        cout << prompt;
        cin >> nilai;
    }
    return nilai;
}

void tampilkanMenu(int &pilihan) {
    cout << "\n==========================================" << endl;
    cout << "  E-COMMERCE MARKETPLACE MANAGEMENT SYSTEM" << endl;
    cout << "==========================================" << endl;
    cout << "1. Tambah Seller" << endl;
    cout << "2. Tambah Produk" << endl;
    cout << "3. Tampilkan Seller" << endl;
    cout << "4. Tampilkan Produk" << endl;
    cout << "5. Cari Seller" << endl;
    cout << "6. Cari Produk" << endl;
    cout << "7. Ubah Produk" << endl;
    cout << "8. Hapus Produk" << endl;
    cout << "9. Hapus Seller" << endl;
    cout << "10. Sorting" << endl;
    cout << "11. Cari Produk berdasarkan Range Harga" << endl;
    cout << "0. Keluar" << endl;
    cout << "==========================================" << endl;
    cout << "Pilih menu (0-11): ";
    cin >> pilihan;
}

void inputDataSeller(ListSeller &L) {
    infotypeSeller data;
    cout << "\n--- Tambah Seller Baru ---" << endl;
    // 1. Tampilkan seluruh ID Seller yang sudah ada
    showAllIDSeller(L);
    cout << "Format ID Seller diawali 'SLR..' (contoh: SLR22)" << endl;
    cout << "ID Seller       : ";
    cin >> data.idSeller;

    if (findSeller(L, data.idSeller) != nullptr) {
        cout << "Gagal. ID Seller sudah terdaftar!" << endl;
    } else {
        cout << "Nama Seller     : ";
        cin >> data.namaSeller;
        cout << "Nama Toko       : ";
        cin >> data.namaToko;
        showKategoriSellerUnik(L);
        cout << "Kategori Seller : ";
        cin >> data.kategori;
        cout << "No. Telepon     : ";
        cin >> data.noTelp;
        cout << "Alamat          : ";
        cin >> data.alamat;

        adrSeller P = alokasiSeller(data);
        insertLastSeller(L, P);
        cout << "Sukses. Seller berhasil ditambahkan." << endl;

        cout << "\n--- Data Seller Terbaru ---" << endl;
        showAllSeller(L);
    }
}

void inputDataProduk(ListSeller &L) {
    string idSeller;
    showAllSeller(L);
    cout << "\n--- Tambah Produk ke Seller ---" << endl;
    cout << "Format ID Seller diawali 'SLR..' (contoh: SLR01)" << endl;
    cout << "Masukkan ID Seller tujuan: ";
    cin >> idSeller;

    adrSeller S = findSeller(L, idSeller);
    if (S == nullptr) {
        cout << "Gagal. Seller dengan ID " << idSeller << " tidak ditemukan!" << endl;
    } else {
        // 2. Setelah masukin ID Seller, tampilkan semua produk yang ada di seller tersebut
        cout << "\n--- Produk yang Sudah Ada di Seller Ini ---" << endl;
        showProdukBySeller(S);

        infotypeProduk data;
        adrSeller pemilikDummy = nullptr;
        cout << "\nFormat ID Produk diawali 'PRD..' (contoh: PRD42)" << endl;
        cout << "ID Produk   : ";
        cin >> data.idProduk;

        if (findProduk(L, data.idProduk, pemilikDummy) != nullptr) {
            cout << "Gagal. ID Produk sudah digunakan!" << endl;
        } else {
            cout << "Nama Produk : ";
            cin >> data.namaProduk;
            data.harga = inputAngkaNonNegatif("Harga (Rp)  : ");
            data.stok  = inputAngkaNonNegatif("Stok        : ");
            showKategoriProdukUnik(L);
            cout << "Kategori    : ";
            cin >> data.kategori;

            adrProduk P = alokasiProduk(data);
            insertFirstProduk(S, P);
            cout << "[Sukses] Produk berhasil ditambahkan ke toko " << S->info.namaToko << endl;

            cout << "\n--- Data Produk Terbaru ---" << endl;
            showProdukBySeller(S);
        }
    }
}

void menuTampilkanSeller(ListSeller L) {
    int sub;
    cout << "\n--- Tampilkan Seller ---" << endl;
    cout << "1. Tampilkan Semua Seller" << endl;
    cout << "2. Tampilkan Berdasarkan Kategori" << endl;
    cout << "Pilih (1-2): ";
    cin >> sub;

    if (sub == 1) {
        showAllSeller(L);
    } else if (sub == 2) {
        // 3. Sebelum masukin kategori seller, tampilkan dulu seluruh kategori seller yang ada
        showKategoriSellerUnik(L);
        string kat;
        cout << "Masukkan Kategori Seller: ";
        cin >> kat;
        showSellerByKategori(L, kat);
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

void menuTampilkanProduk(ListSeller L) {
    int sub;
    cout << "\n--- Tampilkan Produk ---" << endl;
    cout << "1. Tampilkan Semua Produk" << endl;
    cout << "2. Tampilkan Semua Produk Berdasarkan Kategori Seller" << endl;
    cout << "3. Tampilkan Semua Produk Berdasarkan Kategori Produk" << endl;
    cout << "4. Tampilkan Produk Berdasarkan ID Seller" << endl;
    cout << "Pilih (1-4): ";
    cin >> sub;

    if (sub == 1) {
        showAllProduk(L);
    } else if (sub == 2) {
        // 4. Sebelum masukin kategori seller, tampilkan dulu seluruh kategori seller yang ada
        showKategoriSellerUnik(L);
        string katSeller;
        cout << "Masukkan Kategori Seller: ";
        cin >> katSeller;
        showProdukByKategoriSeller(L, katSeller);
    } else if (sub == 3) {
        // 5. Sebelum masukin kategori produk, tampilkan dulu seluruh kategori produk yang ada
        showKategoriProdukUnik(L);
        string katProduk;
        cout << "Masukkan Kategori Produk: ";
        cin >> katProduk;
        showProdukByKategoriProduk(L, katProduk);
    } else if (sub == 4) {
        showAllSeller(L);
        string idSeller;
        cout << "Format ID Seller diawali 'SLR..' (contoh: SLR01)" << endl;
        cout << "Masukkan ID Seller: ";
        cin >> idSeller;
        adrSeller S = findSeller(L, idSeller);
        if (S == nullptr) {
            cout << "Seller tidak ditemukan." << endl;
        } else {
            showProdukBySeller(S);
        }
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

void menuCariSeller(ListSeller L) {
    // 6. Dua sub-menu cari seller: berdasarkan ID dan Nama
    int sub;
    cout << "\n--- Cari Seller ---" << endl;
    cout << "1. Cari Berdasarkan ID Seller" << endl;
    cout << "2. Cari Berdasarkan Nama Seller / Nama Toko" << endl;
    cout << "Pilih (1-2): ";
    cin >> sub;

    adrSeller S = nullptr;
    if (sub == 1) {
        string idSeller;
        cout << "Format ID Seller diawali 'SLR..' (contoh: SLR01)" << endl;
        cout << "Masukkan ID Seller: ";
        cin >> idSeller;
        S = findSeller(L, idSeller);
    } else if (sub == 2) {
        string nama;
        cout << "Masukkan Nama Seller atau Nama Toko: ";
        cin >> nama;
        S = findSellerByNama(L, nama);
    } else {
        cout << "Pilihan tidak valid." << endl;
        return;
    }

    if (S == nullptr) {
        cout << "Seller tidak ditemukan." << endl;
    } else {
        cout << "\n[Ditemukan]" << endl;
        cout << "ID Seller   : " << S->info.idSeller << endl;
        cout << "Nama Seller : " << S->info.namaSeller << endl;
        cout << "Nama Toko   : " << S->info.namaToko << endl;
        cout << "Kategori    : " << S->info.kategori << endl;
        cout << "No. Telepon : " << S->info.noTelp << endl;
        cout << "Alamat      : " << S->info.alamat << endl;
    }
}

void menuCariProduk(ListSeller L) {
    // 6. Dua sub-menu cari produk: berdasarkan ID dan Nama
    int sub;
    cout << "\n--- Cari Produk ---" << endl;
    cout << "1. Cari Berdasarkan ID Produk" << endl;
    cout << "2. Cari Berdasarkan Nama Produk" << endl;
    cout << "Pilih (1-2): ";
    cin >> sub;

    adrProduk P = nullptr;
    adrSeller pemilik = nullptr;

    if (sub == 1) {
        string idProduk;
        cout << "Format ID Produk diawali 'PRD..' (contoh: PRD01)" << endl;
        cout << "Masukkan ID Produk: ";
        cin >> idProduk;
        P = findProduk(L, idProduk, pemilik);
    } else if (sub == 2) {
        string namaProduk;
        cout << "Masukkan Nama Produk: ";
        cin >> namaProduk;
        P = findProdukByNama(L, namaProduk, pemilik);
    } else {
        cout << "Pilihan tidak valid." << endl;
        return;
    }

    if (P == nullptr) {
        cout << "Produk tidak ditemukan." << endl;
    } else {
        cout << "\n[Ditemukan]" << endl;
        cout << "ID Produk   : " << P->info.idProduk << endl;
        cout << "Nama Produk : " << P->info.namaProduk << endl;
        cout << "Kategori    : " << P->info.kategori << endl;
        cout << "Harga       : Rp" << P->info.harga << endl;
        cout << "Stok        : " << P->info.stok << endl;
        cout << "Toko Pemilik: " << pemilik->info.namaToko << " (" << pemilik->info.idSeller << ")" << endl;
    }
}

void menuUbahProduk(ListSeller &L) {
    cout << "\n--- Daftar Seluruh Produk yang Tersedia ---" << endl;
    showAllProduk(L);

    string idProduk;
    adrSeller pemilik = nullptr;
    cout << "\n--- Ubah Data Produk ---" << endl;
    cout << "Format ID Produk diawali 'PRD..' (contoh: PRD01)" << endl;
    cout << "Masukkan ID Produk yang ingin diubah: ";
    cin >> idProduk;

    adrProduk P = findProduk(L, idProduk, pemilik);
    if (P == nullptr) {
        cout << "Gagal. Produk tidak ditemukan." << endl;
    } else {
        infotypeProduk dataBaru;
        dataBaru.idProduk = P->info.idProduk;
        cout << "Nama Produk Baru : ";
        cin >> dataBaru.namaProduk;
        dataBaru.harga = inputAngkaNonNegatif("Harga Baru       : ");
        dataBaru.stok  = inputAngkaNonNegatif("Stok Baru        : ");
        showKategoriProdukUnik(L);
        cout << "Kategori Baru    : ";
        cin >> dataBaru.kategori;

        updateProduk(P, dataBaru);
        cout << "Sukses. Data produk berhasil diperbarui." << endl;

        cout << "\n--- Data Seluruh Produk Terbaru ---" << endl;
        showAllProduk(L);
    }
}

void menuHapusProduk(ListSeller &L) {
    cout << "\n--- Hapus Produk ---" << endl;
    // 7. Sebelum masukin ID Seller, tampilkan seluruh ID Seller
    showAllIDSeller(L);

    string idSeller;
    cout << "Format ID Seller diawali 'SLR..' (contoh: SLR01)" << endl;
    cout << "Masukkan ID Seller: ";
    cin >> idSeller;

    adrSeller S = findSeller(L, idSeller);
    if (S == nullptr) {
        cout << "Gagal. Seller tidak ditemukan." << endl;
    } else if (S->firstProduk == nullptr) {
        cout << "Seller ini tidak memiliki produk untuk dihapus." << endl;
    } else {
        // 8. Setelah input ID Seller, tampilkan produk yang ada di seller tersebut sebelum dihapus
        cout << "\n--- Daftar Produk pada Seller Ini Sebelum Dihapus ---" << endl;
        showProdukBySeller(S);

        int opsi;
        cout << "\nMetode Hapus Produk:" << endl;
        cout << "1. Hapus Produk Pertama" << endl;
        cout << "2. Hapus Produk Terakhir" << endl;
        cout << "3. Hapus Berdasarkan ID Produk" << endl;
        cout << "Pilih (1-3): ";
        cin >> opsi;

        if (opsi == 1) {
            adrProduk hapus = nullptr;
            deleteFirstProduk(S, hapus);
            if (hapus != nullptr) {
                cout << "Sukses. Produk " << hapus->info.namaProduk << " berhasil dihapus." << endl;
                delete hapus;

                cout << "\n--- Sisa Data Produk Terbaru ---" << endl;
                showProdukBySeller(S);
            }
        } else if (opsi == 2) {
            adrProduk hapus = nullptr;
            deleteLastProduk(S, hapus);
            if (hapus != nullptr) {
                cout << "Sukses. Produk " << hapus->info.namaProduk << " berhasil dihapus." << endl;
                delete hapus;

                cout << "\n--- Sisa Data Produk Terbaru ---" << endl;
                showProdukBySeller(S);
            }
        } else if (opsi == 3) {
            string idProduk;
            bool berhasil = false;
            cout << "Format ID Produk diawali 'PRD..' (contoh: PRD01)" << endl;
            cout << "Masukkan ID Produk: ";
            cin >> idProduk;
            deleteProdukByID(S, idProduk, berhasil);
            if (berhasil) {
                cout << "Sukses. Produk berhasil dihapus." << endl;

                cout << "\n--- Sisa Data Produk Terbaru ---" << endl;
                showProdukBySeller(S);
            } else {
                cout << "Gagal. ID Produk tidak ditemukan pada seller ini." << endl;
            }
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuHapusSeller(ListSeller &L) {
    if (L.first == nullptr) {
        cout << "\nList seller masih kosong." << endl;
    } else {
        // 9. Sebelum masuk ke pilihan hapus seller, tampilkan dulu daftar seller yang ada
        cout << "\n--- Daftar Seller yang Tersedia ---" << endl;
        showAllSeller(L);

        int opsi;
        cout << "\n--- Hapus Seller ---" << endl;
        cout << "1. Hapus Seller Pertama" << endl;
        cout << "2. Hapus Seller Terakhir" << endl;
        cout << "3. Hapus Berdasarkan ID Seller" << endl;
        cout << "Pilih (1-3): ";
        cin >> opsi;

        if (opsi == 1) {
            adrSeller hapus = nullptr;
            deleteFirstSeller(L, hapus);
            if (hapus != nullptr) {
                cout << "Sukses. Seller " << hapus->info.namaToko << " beserta produknya dihapus." << endl;
                delete hapus;

                cout << "\n--- Sisa Data Seller Terbaru ---" << endl;
                showAllSeller(L);
            }
        } else if (opsi == 2) {
            adrSeller hapus = nullptr;
            deleteLastSeller(L, hapus);
            if (hapus != nullptr) {
                cout << "Sukses. Seller " << hapus->info.namaToko << " beserta produknya dihapus." << endl;
                delete hapus;

                cout << "\n--- Sisa Data Seller Terbaru ---" << endl;
                showAllSeller(L);
            }
        } else if (opsi == 3) {
            string idSeller;
            bool berhasil = false;
            cout << "Format ID Seller diawali 'SLR..' (contoh: SLR01)" << endl;
            cout << "Masukkan ID Seller: ";
            cin >> idSeller;
            deleteSellerByID(L, idSeller, berhasil);
            if (berhasil) {
                cout << "Sukses. Seller beserta seluruh produknya berhasil dihapus." << endl;

                cout << "\n--- Sisa Data Seller Terbaru ---" << endl;
                showAllSeller(L);
            } else {
                cout << "Gagal.ID Seller tidak ditemukan." << endl;
            }
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuCariProdukRangeHarga(ListSeller L) {
    // 11. Sebelum input kategori produk, tampilkan semua daftar produk & kategori
    cout << "\n--- Daftar Seluruh Produk yang Tersedia ---" << endl;
    showAllProduk(L);
    showKategoriProdukUnik(L);

    string kategori;
    int pilihRange, minHarga = 0, maxHarga = 0;

    cout << "\n--- Cari Produk Berdasarkan Range Harga ---" << endl;
    cout << "Masukkan Kategori Produk: ";
    cin >> kategori;

    cout << "Masukkan Range Harga:" << endl;
    cout << "1. 50.000 - 200.000" << endl;
    cout << "2. 200.000 - 500.000" << endl;
    cout << "3. 500.000 - 1.000.000" << endl;
    cout << "4. 1.000.000 - 5.000.000" << endl;
    cout << "5. 5.000.000 - 10.000.000" << endl;
    cout << "6. Lainnya (input sendiri)" << endl;
    cout << "Pilih (1-6): ";
    cin >> pilihRange;

    if (pilihRange == 1) {
        minHarga = 50000;
        maxHarga = 200000;
    } else if (pilihRange == 2) {
        minHarga = 200000;
        maxHarga = 500000;
    } else if (pilihRange == 3) {
        minHarga = 500000;
        maxHarga = 1000000;
    } else if (pilihRange == 4) {
        minHarga = 1000000;
        maxHarga = 5000000;
    } else if (pilihRange == 5) {
        minHarga = 5000000;
        maxHarga = 10000000;
    } else if (pilihRange == 6) {
        minHarga = inputAngkaNonNegatif("Masukkan Harga Minimum  : ");
        maxHarga = inputAngkaNonNegatif("Masukkan Harga Maksimum : ");
        if (minHarga > maxHarga) {
            int temp = minHarga;
            minHarga = maxHarga;
            maxHarga = temp;
        }
    } else {
        cout << "Gagal. Pilihan tidak valid." << endl;
        return;
    }

    cariProdukByKategoriDanHarga(L, kategori, minHarga, maxHarga);
}

int main() {
    ListSeller L;
    createListSeller(L);
    initDummyData(L);
    int pilihan = -1;
    int pilihanSort;
    string idTarget;

    while (pilihan != 0) {
        tampilkanMenu(pilihan);
        if (pilihan == 1) {
            inputDataSeller(L);
        } else if (pilihan == 2) {
            inputDataProduk(L);
        } else if (pilihan == 3) {
            menuTampilkanSeller(L);
        } else if (pilihan == 4) {
            menuTampilkanProduk(L);
        } else if (pilihan == 5) {
            menuCariSeller(L);
        } else if (pilihan == 6) {
            menuCariProduk(L);
        } else if (pilihan == 7) {
            menuUbahProduk(L);
        } else if (pilihan == 8) {
            menuHapusProduk(L);
        } else if (pilihan == 9) {
            menuHapusSeller(L);
        } else if (pilihan == 10) {
            // 10. Saat masuk menu sorting, tampilkan semua daftar seller yang ada
            cout << "\n--- Daftar Seller yang Tersedia ---" << endl;
            showAllSeller(L);

            cout << "\n=== MENU SORTING PRODUK ===" << endl;
            cout << "1. Harga Termurah" << endl;
            cout << "2. Harga Termahal" << endl;
            cout << "3. Stok Terbanyak" << endl;
            cout << "4. Stok Tersedikit" << endl;
            cout << "Pilih tipe sorting (1-4): ";
            cin >> pilihanSort;

            cout << "Format ID Seller diawali 'SLR..' (contoh: SLR01)" << endl;
            cout << "Masukkan ID Seller: ";
            cin >> idTarget;
            adrSeller S = findSeller(L, idTarget);
            if (S != nullptr) {
                sortProdukBySeller(S, pilihanSort);
                showProdukBySeller(S);
            } else {
                cout << "Seller tidak ditemukan!" << endl;
            }
        } else if (pilihan == 11) {
            menuCariProdukRangeHarga(L);
        } else if (pilihan == 0) {
            cout << "Program selesai. Terima kasih!" << endl;
        } else {
            cout << "Pilihan tidak valid, silakan masukkan angka 0-11." << endl;
        }
    }

    return 0;
}
