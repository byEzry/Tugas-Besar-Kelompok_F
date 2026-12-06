#include "interface.h"
#include "Khusus/header/khusus.h"
#include "Bonus/header/bonus.h"

infotype_konser inputDataKonser() {
    infotype_konser x;
    cout << "ID Konser     : ";
    getline(cin >> ws, x.idKonser);
    cout << "Nama Konser   : ";
    getline(cin >> ws, x.namaKonser);
    cout << "Tanggal       : ";
    getline(cin >> ws, x.tanggal);
    cout << "Harga Satuan  : ";
    cin >> x.hargaSatuan;
    cout << "Kapasitas     : ";
    cin >> x.kapasitas;
    return x;
}

infotype_penampilan inputDataPenampilan() {
    infotype_penampilan x;
    cout << "Urutan Tampil : ";
    cin >> x.urutanTampil;
    cout << "Honor         : ";
    cin >> x.honor;
    return x;
}

void menu(ListKonser &LK, ListArtis &LA, BST &T) {
    system("cls");
    int pilih;
    cout << "================================================" << endl;
    cout << "||       Sistem Event Konser (Event.fun)      ||" << endl;
    cout << "================================================" << endl;
    cout << "|| 1. Fitur Umum                              ||" << endl;
    cout << "|| 2. Fitur Khusus                            ||" << endl;
    cout << "|| 3. Fitur Bonus                             ||" << endl;
    cout << "================================================" << endl;
    cout << "|| 0. Exit                                    ||" << endl;
    cout << "================================================" << endl;
    cout << "Pilih : ";
    cin >> pilih;
    switch (pilih) {
        case 1:
            menuFiturUmum(LK, LA, T);
            break;
        case 2:
            menuFiturKhusus(LK, LA, T);
            break;
        case 3:
            menuFiturBonus(LK, LA, T);
            break;
        case 0:
            break;
        default:
            menu(LK, LA, T);
    }
}

void menuFiturUmum(ListKonser &LK, ListArtis &LA, BST &T) {
    system("cls");
    int pilih;
    cout << "================================================" << endl;
    cout << "||       Sistem Event Konser (Event.fun)      ||" << endl;
    cout << "||                  Fitur Umum                ||" << endl;
    cout << "================================================" << endl;
    cout << "|| 1. Konser                                  ||" << endl;
    cout << "|| 2. Artis                                   ||" << endl;
    cout << "|| 3. Penampilan                              ||" << endl;
    cout << "|| 4. Penjualan Tiket                         ||" << endl;
    cout << "================================================" << endl;
    cout << "|| 0. Kembali                                 ||" << endl;
    cout << "================================================" << endl;
    cout << "Pilih : ";
    cin >> pilih;
    switch (pilih) {
        case 1:
            menuFiturUmumKonser(LK, LA, T);
            break;
        case 2:
            menuFiturUmumArtis(LK, LA, T);
            break;
        case 3:
            menuFiturUmumPenampilan(LK, LA, T);
            break;
        case 4:
            menuFiturUmumPenjualan(LK, LA, T);
            break;
        case 0:
            menu(LK, LA, T);
            break;
        default:
            menuFiturUmum(LK, LA, T);
    }
}

void menuFiturUmumPenampilan(ListKonser &LK, ListArtis &LA, BST &T) {
    system("cls");
    int pilih;
    cout << "================================================" << endl;
    cout << "||       Sistem Event Konser (Event.fun)      ||" << endl;
    cout << "||            Fitur Umum Penampilan           ||" << endl;
    cout << "================================================" << endl;
    cout << "|| 1. Tambah Penampilan (first)               ||" << endl;
    cout << "|| 2. Tambah Penampilan (after)               ||" << endl;
    cout << "|| 3. Tambah Penampilan (last)                ||" << endl;
    cout << "|| 4. Hapus Penampilan (first)                ||" << endl;
    cout << "|| 5. Hapus Penampilan (after)                ||" << endl;
    cout << "|| 6. Hapus Penampilan (last)                 ||" << endl;
    cout << "|| 7. Cari Penampilan (Urutan Tampil)         ||" << endl;
    cout << "|| 8. Tampilkan Seluruh Penampilan            ||" << endl;
    cout << "================================================" << endl;
    cout << "|| 0. Kembali                                 ||" << endl;
    cout << "================================================" << endl;
    cout << "Pilih : ";
    cin >> pilih;

    switch (pilih) {
        case 1: {
            string idKonser, idArtis;
            cout << "ID Konser tujuan : ";
            getline(cin >> ws, idKonser);
            adrKonser k = findKonserById(LK, idKonser);
            if (k == nullptr) {
                cout << "Konser tidak ditemukan." << endl;
            } else {
                cout << "ID Artis tampil  : ";
                getline(cin >> ws, idArtis);
                adrArtis a = findArtis(LA, idArtis);
                if (a == nullptr) {
                    cout << "Artis tidak ditemukan." << endl;
                } else {
                    infotype_penampilan x = inputDataPenampilan();
                    adrPenampilan p = alokasiPenampilan(x);
                    p->artis = a;
                    insertfirst(k->penampilan, p);
                    cout << "Penampilan berhasil ditambahkan di awal." << endl;
                }
            }
            system("pause");
            menuFiturUmumPenampilan(LK, LA, T);
            break;
        }
        case 2: {
            string idKonser, idArtis;
            int urutanPrec;
            cout << "ID Konser tujuan : ";
            getline(cin >> ws, idKonser);
            adrKonser k = findKonserById(LK, idKonser);
            if (k == nullptr) {
                cout << "Konser tidak ditemukan." << endl;
            } else {
                cout << "Urutan tampil acuan (prec) : ";
                cin >> urutanPrec;
                adrPenampilan prec = findPenampilanByUrutan(k->penampilan, urutanPrec);
                if (prec == nullptr) {
                    cout << "Penampilan acuan tidak ditemukan." << endl;
                } else {
                    cout << "ID Artis tampil  : ";
                    getline(cin >> ws, idArtis);
                    adrArtis a = findArtis(LA, idArtis);
                    if (a == nullptr) {
                        cout << "Artis tidak ditemukan." << endl;
                    } else {
                        infotype_penampilan x = inputDataPenampilan();
                        adrPenampilan p = alokasiPenampilan(x);
                        p->artis = a;
                        insertafter(k->penampilan, p, prec);
                        cout << "Penampilan berhasil ditambahkan setelah urutan #" << urutanPrec << "." << endl;
                    }
                }
            }
            system("pause");
            menuFiturUmumPenampilan(LK, LA, T);
            break;
        }
        case 3: {
            string idKonser;
            cout << "ID Konser tujuan : ";
            getline(cin >> ws, idKonser);
            adrKonser k = findKonserById(LK, idKonser);
            if (k == nullptr) {
                cout << "Konser tidak ditemukan." << endl;
            } else {
                createDataPenampilan(k->penampilan, LA);
                cout << "Penampilan berhasil ditambahkan di akhir." << endl;
            }
            system("pause");
            menuFiturUmumPenampilan(LK, LA, T);
            break;
        }
        case 4: {
            string idKonser;
            cout << "ID Konser tujuan : ";
            getline(cin >> ws, idKonser);
            adrKonser k = findKonserById(LK, idKonser);
            if (k == nullptr) {
                cout << "Konser tidak ditemukan." << endl;
            } else {
                adrPenampilan p = nullptr;
                deletefirst(k->penampilan, p);
                if (p == nullptr) {
                    cout << "Daftar penampilan kosong." << endl;
                } else {
                    dealokasiPenampilan(p);
                    cout << "Penampilan pertama berhasil dihapus." << endl;
                }
            }
            system("pause");
            menuFiturUmumPenampilan(LK, LA, T);
            break;
        }
        case 5: {
            string idKonser;
            int urutanPrec;
            cout << "ID Konser tujuan : ";
            getline(cin >> ws, idKonser);
            adrKonser k = findKonserById(LK, idKonser);
            if (k == nullptr) {
                cout << "Konser tidak ditemukan." << endl;
            } else {
                cout << "Urutan tampil acuan (prec) : ";
                cin >> urutanPrec;
                adrPenampilan prec = findPenampilanByUrutan(k->penampilan, urutanPrec);
                adrPenampilan p = nullptr;
                deleteafter(k->penampilan, p, prec);
                if (p == nullptr) {
                    cout << "Tidak ada penampilan yang dapat dihapus setelah urutan tersebut." << endl;
                } else {
                    dealokasiPenampilan(p);
                    cout << "Penampilan berhasil dihapus." << endl;
                }
            }
            system("pause");
            menuFiturUmumPenampilan(LK, LA, T);
            break;
        }
        case 6: {
            string idKonser;
            cout << "ID Konser tujuan : ";
            getline(cin >> ws, idKonser);
            adrKonser k = findKonserById(LK, idKonser);
            if (k == nullptr) {
                cout << "Konser tidak ditemukan." << endl;
            } else {
                adrPenampilan p = nullptr;
                deletelast(k->penampilan, p);
                if (p == nullptr) {
                    cout << "Daftar penampilan kosong." << endl;
                } else {
                    dealokasiPenampilan(p);
                    cout << "Penampilan terakhir berhasil dihapus." << endl;
                }
            }
            system("pause");
            menuFiturUmumPenampilan(LK, LA, T);
            break;
        }
        case 7: {
            string idKonser;
            int urutan;
            cout << "ID Konser tujuan : ";
            getline(cin >> ws, idKonser);
            adrKonser k = findKonserById(LK, idKonser);
            if (k == nullptr) {
                cout << "Konser tidak ditemukan." << endl;
            } else {
                cout << "Urutan tampil yang dicari : ";
                cin >> urutan;
                adrPenampilan p = findPenampilanByUrutan(k->penampilan, urutan);
                if (p == nullptr) {
                    cout << "Penampilan tidak ditemukan." << endl;
                } else {
                    cout << "Urutan #" << p->info.urutanTampil << " | Honor: Rp" << p->info.honor;
                    if (p->artis != nullptr) {
                        cout << " | Artis: " << p->artis->info.namaArtis;
                    }
                    cout << endl;
                }
            }
            system("pause");
            menuFiturUmumPenampilan(LK, LA, T);
            break;
        }
        case 8: {
            if (isemptyKonser(LK)) {
                cout << "List Konser kosong." << endl;
            } else {
                adrKonser k = LK.first;
                while (k != nullptr) {
                    cout << "[" << k->info.idKonser << "] " << k->info.namaKonser << endl;
                    printInfoPenampilan(k->penampilan);
                    k = k->next;
                }
            }
            system("pause");
            menuFiturUmumPenampilan(LK, LA, T);
            break;
        }
        case 0:
            menuFiturUmum(LK, LA, T);
            break;
        default:
            menuFiturUmumPenampilan(LK, LA, T);
    }
}

void menuFiturUmumKonser(ListKonser &LK, ListArtis &LA, BST &T) {
    system("cls");
    int pilih;
    cout << "================================================" << endl;
    cout << "||       Sistem Event Konser (Event.fun)      ||" << endl;
    cout << "||              Fitur Umum Konser             ||" << endl;
    cout << "================================================" << endl;
    cout << "|| 1. Tambah Konser (first)                   ||" << endl;
    cout << "|| 2. Tambah Konser (after)                   ||" << endl;
    cout << "|| 3. Tambah Konser (last)                    ||" << endl;
    cout << "|| 4. Hapus Konser (first)                    ||" << endl;
    cout << "|| 5. Hapus Konser (after)                    ||" << endl;
    cout << "|| 6. Hapus Konser (last)                     ||" << endl;
    cout << "|| 7. Cari Konser (ID Konser)                 ||" << endl;
    cout << "|| 8. Tampilkan Seluruh Data Konser           ||" << endl;
    cout << "================================================" << endl;
    cout << "|| 0. Kembali                                 ||" << endl;
    cout << "================================================" << endl;
    cout << "Pilih : ";
    cin >> pilih;

    switch (pilih) {
        case 1: {
            infotype_konser x = inputDataKonser();
            adrKonser p = alokasiKonser(x);
            insertfirst(LK, p);
            cout << "Konser berhasil ditambahkan di awal." << endl;
            system("pause");
            menuFiturUmumKonser(LK, LA, T);
            break;
        }
        case 2: {
            string idPrec;
            cout << "ID Konser acuan (prec) : ";
            getline(cin >> ws, idPrec);
            adrKonser prec = findKonserById(LK, idPrec);
            if (prec == nullptr) {
                cout << "Konser acuan tidak ditemukan." << endl;
            } else {
                infotype_konser x = inputDataKonser();
                adrKonser p = alokasiKonser(x);
                insertafter(LK, p, prec);
                cout << "Konser berhasil ditambahkan setelah " << idPrec << "." << endl;
            }
            system("pause");
            menuFiturUmumKonser(LK, LA, T);
            break;
        }
        case 3: {
            infotype_konser x = inputDataKonser();
            adrKonser p = alokasiKonser(x);
            insertlast(LK, p);
            cout << "Konser berhasil ditambahkan di akhir." << endl;
            system("pause");
            menuFiturUmumKonser(LK, LA, T);
            break;
        }
        case 4: {
            adrKonser p = nullptr;
            deletefirst(LK, p);
            if (p == nullptr) {
                cout << "List Konser kosong." << endl;
            } else {
                dealokasiKonser(p);
                cout << "Konser pertama berhasil dihapus." << endl;
            }
            system("pause");
            menuFiturUmumKonser(LK, LA, T);
            break;
        }
        case 5: {
            string idPrec;
            cout << "ID Konser acuan (prec) : ";
            getline(cin >> ws, idPrec);
            adrKonser prec = findKonserById(LK, idPrec);
            adrKonser p = nullptr;
            deleteafter(LK, p, prec);
            if (p == nullptr) {
                cout << "Tidak ada konser yang dapat dihapus setelah ID tersebut." << endl;
            } else {
                dealokasiKonser(p);
                cout << "Konser berhasil dihapus." << endl;
            }
            system("pause");
            menuFiturUmumKonser(LK, LA, T);
            break;
        }
        case 6: {
            adrKonser p = nullptr;
            deletelast(LK, p);
            if (p == nullptr) {
                cout << "List Konser kosong." << endl;
            } else {
                dealokasiKonser(p);
                cout << "Konser terakhir berhasil dihapus." << endl;
            }
            system("pause");
            menuFiturUmumKonser(LK, LA, T);
            break;
        }
        case 7: {
            string idKonser;
            cout << "Masukkan ID Konser yang dicari : ";
            getline(cin >> ws, idKonser);
            adrKonser p = findKonserById(LK, idKonser);
            if (p == nullptr) {
                cout << "Konser tidak ditemukan." << endl;
            } else {
                cout << "[" << p->info.idKonser << "] " << p->info.namaKonser << endl;
                cout << "Tanggal      : " << p->info.tanggal << endl;
                cout << "Harga Satuan : Rp" << p->info.hargaSatuan << endl;
                cout << "Kapasitas    : " << p->info.kapasitas << endl;
                printInfoPenampilan(p->penampilan);
            }
            system("pause");
            menuFiturUmumKonser(LK, LA, T);
            break;
        }
        case 8: {
            printInfoKonser(LK);
            system("pause");
            menuFiturUmumKonser(LK, LA, T);
            break;
        }
        case 0:
            menuFiturUmum(LK, LA, T);
            break;
        default:
            menuFiturUmumKonser(LK, LA, T);
    }
}

void menuFiturUmumArtis(ListKonser &LK, ListArtis &LA, BST &T) {
    system("cls");
    int pilih;
    cout << "================================================" << endl;
    cout << "||       Sistem Event Konser (Event.fun)      ||" << endl;
    cout << "||               Fitur Umum Artis             ||" << endl;
    cout << "================================================" << endl;
    cout << "|| 1. Tambah Artis (first)                    ||" << endl;
    cout << "|| 2. Tambah Artis (after)                    ||" << endl;
    cout << "|| 3. Tambah Artis (last)                     ||" << endl;
    cout << "|| 4. Hapus Artis (first)                     ||" << endl;
    cout << "|| 5. Hapus Artis (after)                     ||" << endl;
    cout << "|| 6. Hapus Artis (last)                      ||" << endl;
    cout << "|| 7. Cari Artis (ID Artis)                   ||" << endl;
    cout << "|| 8. Tampilkan Seluruh Data Artis            ||" << endl;
    cout << "================================================" << endl;
    cout << "|| 0. Kembali                                 ||" << endl;
    cout << "================================================" << endl;
    cout << "Pilih : ";
    cin >> pilih;

    switch (pilih) {
        case 1: {
            infotype_artis x;
            createDataArtis(x);
            adrArtis p = alokasiArtis(x);
            insertFirstArtis(LA, p);
            cout << "Artis berhasil ditambahkan di awal." << endl;
            system("pause");
            menuFiturUmumArtis(LK, LA, T);
            break;
        }
        case 2: {
            string idPrec;
            cout << "ID Artis acuan (prec) : ";
            getline(cin >> ws, idPrec);
            adrArtis prec = findArtis(LA, idPrec);
            if (prec == nullptr) {
                cout << "Artis acuan tidak ditemukan." << endl;
            } else {
                infotype_artis x;
                createDataArtis(x);
                adrArtis p = alokasiArtis(x);
                insertAfterArtis(LA, prec, p);
                cout << "Artis berhasil ditambahkan setelah " << idPrec << "." << endl;
            }
            system("pause");
            menuFiturUmumArtis(LK, LA, T);
            break;
        }
        case 3: {
            infotype_artis x;
            createDataArtis(x);
            adrArtis p = alokasiArtis(x);
            insertLastArtis(LA, p);
            cout << "Artis berhasil ditambahkan di akhir." << endl;
            system("pause");
            menuFiturUmumArtis(LK, LA, T);
            break;
        }
        case 4: {
            if (isEmptyArtis(LA)) {
                cout << "List Artis kosong." << endl;
            } else if (isArtisReferenced(LK, LA.first)) {
                cout << "Gagal! Artis pertama masih terhubung dengan konser." << endl;
            } else {
                adrArtis p = nullptr;
                deleteFirstArtis(LA, p);
                dealokasiArtis(p);
                cout << "Artis pertama berhasil dihapus." << endl;
            }
            system("pause");
            menuFiturUmumArtis(LK, LA, T);
            break;
        }
        case 5: {
            string idPrec;
            cout << "ID Artis acuan (prec) : ";
            getline(cin >> ws, idPrec);
            adrArtis prec = findArtis(LA, idPrec);
            if (prec == nullptr || prec->next == nullptr) {
                cout << "Tidak ada artis yang dapat dihapus setelah ID tersebut." << endl;
            } else if (isArtisReferenced(LK, prec->next)) {
                cout << "Gagal! Artis tersebut masih terhubung dengan konser." << endl;
            } else {
                adrArtis p = nullptr;
                deleteAfterArtis(LA, prec, p);
                dealokasiArtis(p);
                cout << "Artis berhasil dihapus." << endl;
            }
            system("pause");
            menuFiturUmumArtis(LK, LA, T);
            break;
        }
        case 6: {
            if (isEmptyArtis(LA)) {
                cout << "List Artis kosong." << endl;
            } else {
                adrArtis q = LA.first;
                while (q->next != nullptr) {
                    q = q->next;
                }
                if (isArtisReferenced(LK, q)) {
                    cout << "Gagal! Artis terakhir masih terhubung dengan konser." << endl;
                } else {
                    adrArtis p = nullptr;
                    deleteLastArtis(LA, p);
                    dealokasiArtis(p);
                    cout << "Artis terakhir berhasil dihapus." << endl;
                }
            }
            system("pause");
            menuFiturUmumArtis(LK, LA, T);
            break;
        }
        case 7: {
            string idArtis;
            cout << "Masukkan ID Artis yang dicari : ";
            getline(cin >> ws, idArtis);
            adrArtis p = findArtis(LA, idArtis);
            if (p == nullptr) {
                cout << "Artis tidak ditemukan." << endl;
            } else {
                cout << "[" << p->info.idArtis << "] " << p->info.namaArtis
                     << " | Genre: " << p->info.genreMusik
                     << " | Asal: " << p->info.asal << endl;
            }
            system("pause");
            menuFiturUmumArtis(LK, LA, T);
            break;
        }
        case 8: {
            printInfoArtis(LA);
            system("pause");
            menuFiturUmumArtis(LK, LA, T);
            break;
        }
        case 0:
            menuFiturUmum(LK, LA, T);
            break;
        default:
            menuFiturUmumArtis(LK, LA, T);
    }
}

void menuFiturUmumPenjualan(ListKonser &LK, ListArtis &LA, BST &T) {
    system("cls");
    int pilih;
    cout << "================================================" << endl;
    cout << "||       Sistem Event Konser (Event.fun)      ||" << endl;
    cout << "||      Fitur Umum Penjualan Tiket (BST)      ||" << endl;
    cout << "================================================" << endl;
    cout << "|| 1. Tambah Transaksi Penjualan              ||" << endl;
    cout << "|| 2. Hapus Transaksi Penjualan               ||" << endl;
    cout << "|| 3. Cari Transaksi (Jumlah Tiket)           ||" << endl;
    cout << "|| 4. Tampilkan Secara Traversal (in-order)   ||" << endl;
    cout << "|| 5. Tampilkan Secara Traversal (pre-order)  ||" << endl;
    cout << "|| 6. Tampilkan Secara Traversal (post-order) ||" << endl;
    cout << "|| 7. Tampilkan tiket minimum, tiket maksimum,||" << endl;
    cout << "||    tinggi pohon, dan jumlah node           ||" << endl;
    cout << "================================================" << endl;
    cout << "|| 0. Kembali                                 ||" << endl;
    cout << "================================================" << endl;
    cout << "Pilih : ";
    cin >> pilih;

    switch (pilih) {
        case 1: {
            PenjualanTiket x;
            cout << "Nama Pembeli      : ";
            getline(cin >> ws, x.namaPembeli);
            cout << "ID Konser         : ";
            getline(cin >> ws, x.idKonser);
            cout << "Jumlah Tiket      : ";
            cin >> x.jumlahTiket;
            cout << "Total Harga       : ";
            cin >> x.totalHarga;
            cout << "Status Pembayaran : ";
            getline(cin >> ws, x.statusPembayaran);
            adrTiket node = alokasiTiket(x);
            insertBST(T, node);
            cout << "Transaksi berhasil ditambahkan ke BST." << endl;
            system("pause");
            menuFiturUmumPenjualan(LK, LA, T);
            break;
        }
        case 2: {
            int keyTiket;
            string namaPembeli;
            cout << "Masukkan Jumlah Tiket (key) yang akan dihapus : ";
            cin >> keyTiket;
            deleteTiketByKey(T, keyTiket, namaPembeli);
            system("pause");
            menuFiturUmumPenjualan(LK, LA, T);
            break;
        }
        case 3: {
            int keyTiket;
            string namaPembeli;
            cout << "Masukkan Jumlah Tiket (key) yang dicari : ";
            cin >> keyTiket;
            adrTiket found = searchTiket(T, keyTiket, namaPembeli);
            if (found == nullptr) {
                cout << "Transaksi dengan jumlah tiket tersebut tidak ditemukan." << endl;
            } else {
                cout << "Pembeli: " << found->info.namaPembeli
                     << " | ID Konser: " << found->info.idKonser
                     << " | Tiket: " << found->info.jumlahTiket
                     << " | Total: Rp" << found->info.totalHarga
                     << " | Status: " << found->info.statusPembayaran << endl;
            }
            system("pause");
            menuFiturUmumPenjualan(LK, LA, T);
            break;
        }
        case 4: {
            printInOrder(T);
            system("pause");
            menuFiturUmumPenjualan(LK, LA, T);
            break;
        }
        case 5: {
            printPreOrder(T);
            system("pause");
            menuFiturUmumPenjualan(LK, LA, T);
            break;
        }
        case 6: {
            printPostOrder(T);
            system("pause");
            menuFiturUmumPenjualan(LK, LA, T);
            break;
        }
        case 7: {
            if (T.root == nullptr) {
                cout << "BST Penjualan kosong." << endl;
            } else {
                adrTiket pMin = findMin(T);
                adrTiket pMax = findMax(T);
                cout << "Tiket Minimum : " << pMin->info.jumlahTiket << endl;
                cout << "Tiket Maksimum: " << pMax->info.jumlahTiket << endl;
                cout << "Tinggi Pohon  : " << hitungTinggi(T) << endl;
                cout << "Jumlah Node   : " << hitungJumlahNode(T) << endl;
            }
            system("pause");
            menuFiturUmumPenjualan(LK, LA, T);
            break;
        }
        case 0:
            menuFiturUmum(LK, LA, T);
            break;
        default:
            menuFiturUmumPenjualan(LK, LA, T);
    }
}

void menuFiturKhusus(ListKonser &LK, ListArtis &LA, BST &T) {
    system("cls");
    int pilih;
    cout << "================================================" << endl;
    cout << "||       Sistem Event Konser (Event.fun)      ||" << endl;
    cout << "||                 Fitur Khusus               ||" << endl;
    cout << "================================================" << endl;
    cout << "|| 1. Melakukan pembelian tiket dengan        ||" << endl;
    cout << "||    memilih konser dan kategori tiket serta ||" << endl;
    cout << "||    memastikan jumlah tiket tidak melebihi  ||" << endl;
    cout << "||    kapasitas yang tersedia.                ||" << endl;
    cout << "|| 2. Menyimpan transaksi pembelian ke BST    ||" << endl;
    cout << "||    berdasarkan jumlah tiket.               ||" << endl;
    cout << "|| 3. Menampilkan konser dengan jumlah tiket  ||" << endl;
    cout << "||    terjual dan pendapatan tertinggi.       ||" << endl;
    cout << "|| 4. Menampilkan total transaksi aplikasi.   ||" << endl;
    cout << "================================================" << endl;
    cout << "|| 0. Kembali                                 ||" << endl;
    cout << "================================================" << endl;
    cout << "Pilih : ";
    cin >> pilih;

    switch (pilih) {
        case 1:
            beliTiket(LK, T);
            system("pause");
            menuFiturKhusus(LK, LA, T);
            break;
        case 2:
            beliTiket(LK, T);
            system("pause");
            menuFiturKhusus(LK, LA, T);
            break;
        case 3:
            tampilKonserTertinggi(LK, T);
            system("pause");
            menuFiturKhusus(LK, LA, T);
            break;
        case 4:
            tampilTotalTransaksiAplikasi(T);
            system("pause");
            menuFiturKhusus(LK, LA, T);
            break;
        case 0:
            menu(LK, LA, T);
            break;
        default:
            menuFiturKhusus(LK, LA, T);
    }
}

void menuFiturBonus(ListKonser &LK, ListArtis &LA, BST &T) {
    system("cls");
    int pilih;
    cout << "================================================" << endl;
    cout << "||       Sistem Event Konser (Event.fun)      ||" << endl;
    cout << "||                 Fitur Bonus                ||" << endl;
    cout << "================================================" << endl;
    cout << "|| 1. Menampilkan konser dengan jumlah artis  ||" << endl;
    cout << "||    terbanyak.                              ||" << endl;
    cout << "|| 2. Menampilkan artis dengan honor          ||" << endl;
    cout << "||    tertinggi untuk setiap konser.          ||" << endl;
    cout << "|| 3. Menampilkan riwayat pembelian tiket     ||" << endl;
    cout << "||    berdasarkan nama pembeli.               ||" << endl;
    cout << "================================================" << endl;
    cout << "|| 0. Kembali                                 ||" << endl;
    cout << "================================================" << endl;
    cout << "Pilih : ";
    cin >> pilih;

    switch (pilih) {
        case 1:
            tampilKonserArtisTerbanyak(LK, LA, T);
            system("pause");
            menuFiturBonus(LK, LA, T);
            break;
        case 2:
            tampilArtisHonorTertinggiPerKonser(LK, LA, T);
            system("pause");
            menuFiturBonus(LK, LA, T);
            break;
        case 3:
            tampilRiwayatPembeli(LK, LA, T);
            system("pause");
            menuFiturBonus(LK, LA, T);
            break;
        case 0:
            menu(LK, LA, T);
            break;
        default:
            menuFiturBonus(LK, LA, T);
    }
}