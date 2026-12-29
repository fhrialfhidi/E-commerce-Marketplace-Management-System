#include "header.h"
using namespace std;

int inputAngkaNonNegatif(string prompt) {
    int nilai;
    bool valid = false;

    while (!valid) {
        cout << prompt;
        if (!(cin >> nilai)) {
            cout << "[Error] Input harus berupa angka bulat (integer)!" << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        } else if (cin.peek() != '\n' && cin.peek() != EOF) {
            cout << "[Error] Input harus berupa angka bulat (integer), bukan desimal atau huruf!" << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        } else if (nilai < 0) {
            cout << "[Error] Nilai tidak boleh negatif! Masukkan ulang." << endl;
        } else {
            valid = true;
        }
    }

    return nilai;
}

string pilihKategori(DaftarKategori &K, string judul) {
    string hasil = "";
    bool valid = false;

    while (!valid) {
        cout << "\n--- " << judul << " ---" << endl;
        for (int i = 0; i < K.jumlah; i++) {
            cout << (i + 1) << ". " << K.nama[i] << endl;
        }
        cout << "0. Tambah Kategori Baru" << endl;
        cout << "--------------------------------------------" << endl;

        int pilih = inputAngkaNonNegatif("Pilih Kategori (0-" + to_string(K.jumlah) + "): ");
        if (pilih == 0) {
            string katBaru;
            cout << "Masukkan Nama Kategori Baru: ";
            cin >> katBaru;
            tambahKategoriUnik(K, katBaru);
            cout << "[Sukses] Kategori '" << katBaru << "' berhasil ditambahkan." << endl;
            hasil = katBaru;
            valid = true;
        } else if (pilih >= 1 && pilih <= K.jumlah) {
            hasil = K.nama[pilih - 1];
            valid = true;
        } else {
            cout << "[Error] Pilihan tidak valid! Masukkan angka 0-" << K.jumlah << "." << endl;
        }
    }

    return hasil;
}

void tampilkanMenu(int &pilihan) {
    cout << "\n==========================================" << endl;
    cout << "  E-COMMERCE MARKETPLACE MANAGEMENT SYSTEM" << endl;
    cout << "==========================================" << endl;
    cout << "[ MLL ]" << endl;
    cout << "1. Tambah Seller" << endl;
    cout << "2. Tambah Produk" << endl;
    cout << "3. Tampilkan Seller" << endl;
    cout << "4. Tampilkan Produk" << endl;
    cout << "5. Cari Seller" << endl;
    cout << "6. Cari Produk" << endl;
    cout << "7. Ubah Produk" << endl;
    cout << "8. Hapus Produk" << endl;
    cout << "9. Hapus Seller" << endl;
    cout << "10. Cari Produk berdasarkan Range Harga" << endl;
    cout << "\n[ BST ]" << endl;
    cout << "11. Tampilkan & Sorting Produk" << endl;
    cout << "0. Keluar" << endl;
    cout << "==========================================" << endl;
    pilihan = inputAngkaNonNegatif("Pilih menu (0-11): ");
}

void inputDataSeller(ListSeller &L, DaftarKategori &katSeller) {
    infotypeSeller data;
    cout << "\n--- Tambah Seller Baru ---" << endl;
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
        data.kategori = pilihKategori(katSeller, "Daftar Kategori Seller yang Tersedia");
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

void inputDataProduk(ListSeller &L, DaftarKategori &katProduk, BinTree &root) {
    string idSeller;
    showAllIDSeller(L);
    cout << "\n--- Tambah Produk ke Seller ---" << endl;
    cout << "Format ID Seller diawali 'SLR..' (contoh: SLR01)" << endl;
    cout << "Masukkan ID Seller tujuan: ";
    cin >> idSeller;

    adrSeller S = findSeller(L, idSeller);
    if (S == nullptr) {
        cout << "Gagal. Seller dengan ID " << idSeller << " tidak ditemukan!" << endl;
    } else {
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
            data.kategori = pilihKategori(katProduk, "Daftar Kategori Produk yang Tersedia");

            adrProduk P = alokasiProduk(data);
            insertFirstProduk(S, P);
            insertBST(root, P, S);
            cout << "[Sukses] Produk berhasil ditambahkan ke toko " << S->info.namaToko << endl;

            cout << "\n--- Data Produk Terbaru ---" << endl;
            showProdukBySeller(S);
        }
    }
}

void menuTampilkanSeller(ListSeller L, DaftarKategori &katSeller) {
    cout << "\n--- Tampilkan Seller ---" << endl;
    cout << "1. Tampilkan Semua Seller" << endl;
    cout << "2. Tampilkan Berdasarkan Kategori" << endl;
    int sub = inputAngkaNonNegatif("Pilih (1-2): ");

    if (sub == 1) {
        showAllSeller(L);
    } else if (sub == 2) {
        string kat = pilihKategori(katSeller, "Pilih Kategori Seller");
        showSellerByKategori(L, kat);
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

void menuTampilkanProduk(ListSeller L, DaftarKategori &katSeller, DaftarKategori &katProduk) {
    cout << "\n--- Tampilkan Produk ---" << endl;
    cout << "1. Tampilkan Semua Produk" << endl;
    cout << "2. Tampilkan Semua Produk Berdasarkan Kategori Seller" << endl;
    cout << "3. Tampilkan Semua Produk Berdasarkan Kategori Produk" << endl;
    cout << "4. Tampilkan Produk Berdasarkan ID Seller" << endl;
    int sub = inputAngkaNonNegatif("Pilih (1-4): ");

    if (sub == 1) {
        showAllProduk(L);
    } else if (sub == 2) {
        string katSellerDipilih = pilihKategori(katSeller, "Pilih Kategori Seller");
        showProdukByKategoriSeller(L, katSellerDipilih);
    } else if (sub == 3) {
        string katProdukDipilih = pilihKategori(katProduk, "Pilih Kategori Produk");
        showProdukByKategoriProduk(L, katProdukDipilih);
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
    cout << "\n--- Cari Seller ---" << endl;
    cout << "1. Cari Berdasarkan ID Seller" << endl;
    cout << "2. Cari Berdasarkan Nama Seller / Nama Toko" << endl;
    int sub = inputAngkaNonNegatif("Pilih (1-2): ");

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
        cout << "Seller atau Nama Toko tidak ditemukan." << endl;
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
    cout << "\n--- Cari Produk ---" << endl;
    cout << "1. Cari Berdasarkan ID Produk" << endl;
    cout << "2. Cari Berdasarkan Nama Produk" << endl;
    int sub = inputAngkaNonNegatif("Pilih (1-2): ");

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

void menuUbahProduk(ListSeller &L, DaftarKategori &katProduk, BinTree &root) {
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
        dataBaru.harga = inputAngkaNonNegatif("Harga Baru (Rp)  : ");
        dataBaru.stok  = inputAngkaNonNegatif("Stok Baru        : ");
        dataBaru.kategori = pilihKategori(katProduk, "Pilih Kategori Produk Baru");

        root = deleteBST(root, P->info.harga, P->info.idProduk);
        updateProduk(P, dataBaru);
        insertBST(root, P, pemilik);
        cout << "Sukses. Data produk berhasil diperbarui." << endl;

        cout << "\n--- Data Seluruh Produk Terbaru ---" << endl;
        showAllProduk(L);
    }
}

void menuHapusProduk(ListSeller &L, BinTree &root) {
    cout << "\n--- Hapus Produk ---" << endl;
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
        cout << "\n--- Daftar Produk pada Seller Ini Sebelum Dihapus ---" << endl;
        showProdukBySeller(S);

        string idProduk;
        bool berhasil = false;
        cout << "\nFormat ID Produk diawali 'PRD..' (contoh: PRD01)" << endl;
        cout << "Masukkan ID Produk yang ingin dihapus: ";
        cin >> idProduk;

        adrProduk target = findProdukInSeller(S, idProduk);
        if (target != nullptr) {
            root = deleteBST(root, target->info.harga, target->info.idProduk);
        }
        deleteProdukByID(S, idProduk, berhasil);
        if (berhasil) {
            cout << "Sukses. Produk berhasil dihapus." << endl;
            cout << "\n--- Sisa Data Produk Terbaru ---" << endl;
            showProdukBySeller(S);
        } else {
            cout << "Gagal. ID Produk tidak ditemukan pada seller ini." << endl;
        }
    }
}

void menuHapusSeller(ListSeller &L, BinTree &root) {
    if (L.first == nullptr) {
        cout << "\nList seller masih kosong." << endl;
    } else {
        cout << "\n--- Daftar Seller yang Tersedia ---" << endl;
        showAllSeller(L);

        string idSeller;
        bool berhasil = false;
        cout << "\n--- Hapus Seller ---" << endl;
        cout << "Format ID Seller diawali 'SLR..' (contoh: SLR01)" << endl;
        cout << "Masukkan ID Seller yang ingin dihapus: ";
        cin >> idSeller;

        adrSeller target = findSeller(L, idSeller);
        if (target != nullptr) {
            deleteProdukSellerFromBST(root, target);
        }
        deleteSellerByID(L, idSeller, berhasil);
        if (berhasil) {
            cout << "Sukses. Seller beserta seluruh produknya berhasil dihapus." << endl;
            cout << "\n--- Sisa Data Seller Terbaru ---" << endl;
            showAllSeller(L);
        } else {
            cout << "Gagal. ID Seller tidak ditemukan." << endl;
        }
    }
}

void menuCariProdukRangeHarga(ListSeller L, DaftarKategori &katProduk) {
    //cout << "\n--- Daftar Seluruh Produk yang Tersedia ---" << endl;//
    //showAllProduk(L);//

    string kategori = pilihKategori(katProduk, "Pilih Kategori Produk");

    cout << "\n--- Cari Produk Berdasarkan Range Harga ---" << endl;
    cout << "Pilih Range Harga:" << endl;
    cout << "1. 50.000 - 200.000" << endl;
    cout << "2. 200.000 - 500.000" << endl;
    cout << "3. 500.000 - 1.000.000" << endl;
    cout << "4. 1.000.000 - 5.000.000" << endl;
    cout << "5. 5.000.000 - 10.000.000" << endl;
    cout << "6. Lainnya (input sendiri)" << endl;
    int pilihRange = inputAngkaNonNegatif("Pilih (1-6): ");

    int minHarga = 0, maxHarga = 0;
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
            cout << "[Info] Range Harga minimum harus lebih kecil dari maximum. Range Harga di switch." << endl;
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

void menuSortingBST(BinTree root) {
    cout << "\n=== MENU SORTING & TAMPILAN (BST) ===" << endl;
    cout << "1. Tampilkan Seller (Preorder)" << endl;
    cout << "2. Tampilkan Seller (Postorder)" << endl;
    cout << "3. Urutkan Harga Termurah ke Termahal (Inorder)" << endl;
    int sub = inputAngkaNonNegatif("Pilih metode BST (1-3): ");

    if (sub == 1) {
        showBSTPreOrder(root);
    } else if (sub == 2) {
        showBSTPostOrder(root);
    } else if (sub == 3) {
        showBSTInOrder(root);
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

int main() {
    ListSeller L;
    DaftarKategori katSeller, katProduk;
    BinTree rootBST;

    createListSeller(L);
    createBST(rootBST);
    initDummyData(L);
    initKategori(katSeller, katProduk, L);
    buildBSTFromMLL(rootBST, L);

    int pilihan = -1;

    while (pilihan != 0) {
        tampilkanMenu(pilihan);
        if (pilihan == 1) {
            inputDataSeller(L, katSeller);
        } else if (pilihan == 2) {
            inputDataProduk(L, katProduk, rootBST);
        } else if (pilihan == 3) {
            menuTampilkanSeller(L, katSeller);
        } else if (pilihan == 4) {
            menuTampilkanProduk(L, katSeller, katProduk);
        } else if (pilihan == 5) {
            menuCariSeller(L);
        } else if (pilihan == 6) {
            menuCariProduk(L);
        } else if (pilihan == 7) {
            menuUbahProduk(L, katProduk, rootBST);
        } else if (pilihan == 8) {
            menuHapusProduk(L, rootBST);
        } else if (pilihan == 9) {
            menuHapusSeller(L, rootBST);
        } else if (pilihan == 10) {
            menuCariProdukRangeHarga(L, katProduk);
        } else if (pilihan == 11) {
            menuSortingBST(rootBST);
        } else if (pilihan == 0) {
            cout << "Program selesai. Terima kasih!" << endl;
        } else {
            cout << "Pilihan tidak valid, silakan masukkan angka 0-11." << endl;
        }
    }

    return 0;
}
