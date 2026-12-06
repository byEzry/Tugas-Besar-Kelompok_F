
#include "../header/khusus.h"

int hitungTiketTerjualKonser(adrTiket root, string idKonser) {
    if (root == nullptr) {
        return 0;
    }
    int jumlah = 0;
    if (root->info.idKonser == idKonser) {
        jumlah = root->info.jumlahTiket;
    }
    return jumlah + hitungTiketTerjualKonser(root->left, idKonser) + hitungTiketTerjualKonser(root->right, idKonser);
}
int hitungPendapatanKonser(adrTiket root, string idKonser) {
    if (root == nullptr) {
        return 0;
    }
    int pendapatan = 0;
    if (root->info.idKonser == idKonser) {
        pendapatan = root->info.totalHarga;
    }
    return pendapatan + hitungPendapatanKonser(root->left, idKonser) + hitungPendapatanKonser(root->right, idKonser);
}
void hitungStatistikAplikasi(adrTiket root, int &totalTransaksi, int &totalTiket, int &totalPendapatan) {
    if (root == nullptr) {
        return;
    }
    totalTransaksi = totalTransaksi + 1;
    totalTiket = totalTiket + root->info.jumlahTiket;
    totalPendapatan = totalPendapatan + root->info.totalHarga;
    hitungStatistikAplikasi(root->left, totalTransaksi, totalTiket, totalPendapatan);
    hitungStatistikAplikasi(root->right, totalTransaksi, totalTiket, totalPendapatan);
}
void beliTiket(ListKonser LK, BST &T) {
    if (isemptyKonser(LK)) {
        cout << "Belum ada data konser tersedia." << endl;
        return;
    }
    cout << "=== Daftar Konser ===" << endl;
    adrKonser k = LK.first;
    while (k != nullptr) {
        int terjual = hitungTiketTerjualKonser(T.root, k->info.idKonser);
        int sisa = k->info.kapasitas - terjual;
        cout << "[" << k->info.idKonser << "] " << k->info.namaKonser
             << " | Tanggal: " << k->info.tanggal
             << " | Harga Dasar: Rp" << k->info.hargaSatuan
             << " | Sisa Kapasitas: " << sisa << endl;
        k = k->next;
    }
    string idKonser;
    cout << "Masukkan ID Konser yang dipilih : ";
    getline(cin >> ws, idKonser);
    adrKonser dipilih = findKonserById(LK, idKonser);
    if (dipilih == nullptr) {
        cout << "Konser dengan ID tersebut tidak ditemukan." << endl;
        return;
    }
    int terjual = hitungTiketTerjualKonser(T.root, idKonser);
    int sisaKapasitas = dipilih->info.kapasitas - terjual;
    if (sisaKapasitas <= 0) {
        cout << "Maaf, tiket untuk konser ini sudah habis." << endl;
        return;
    }
    int pilihKategori;
    cout << "Pilih Kategori Tiket:" << endl;
    cout << "1. Reguler (Rp" << dipilih->info.hargaSatuan << ")" << endl;
    cout << "2. VIP     (Rp" << dipilih->info.hargaSatuan * 2 << ")" << endl;
    cout << "3. VVIP    (Rp" << dipilih->info.hargaSatuan * 3 << ")" << endl;
    cout << "Pilihan (1-3): ";
    cin >> pilihKategori;
    int hargaTiket = 0;
    string namaKategori = "";
    if (pilihKategori == 1) {
        hargaTiket = dipilih->info.hargaSatuan;
        namaKategori = "Reguler";
    } else if (pilihKategori == 2) {
        hargaTiket = dipilih->info.hargaSatuan * 2;
        namaKategori = "VIP";
    } else if (pilihKategori == 3) {
        hargaTiket = dipilih->info.hargaSatuan * 3;
        namaKategori = "VVIP";
    } else {
        cout << "Kategori tiket tidak valid." << endl;
        return;
    }
    string namaPembeli;
    cout << "Nama Pembeli  : ";
    getline(cin >> ws, namaPembeli);
    int jumlahTiket;
    cout << "Jumlah Tiket (maks " << sisaKapasitas << "): ";
    cin >> jumlahTiket;
    if (jumlahTiket <= 0) {
        cout << "Jumlah tiket harus lebih dari 0." << endl;
        return;
    }
    if (jumlahTiket > sisaKapasitas) {
        cout << "Pembelian gagal! Jumlah tiket melebihi sisa kapasitas (" << sisaKapasitas << ")." << endl;
        return;
    }
    int pilihStatus;
    cout << "Status Pembayaran (1. Lunas / 2. Pending): ";
    cin >> pilihStatus;
    string statusPembayaran = "Pending";
    if (pilihStatus == 1) {
        statusPembayaran = "Lunas";
    }
    PenjualanTiket transaksi;
    transaksi.namaPembeli = namaPembeli;
    transaksi.idKonser = dipilih->info.idKonser;
    transaksi.jumlahTiket = jumlahTiket;
    transaksi.totalHarga = jumlahTiket * hargaTiket;
    transaksi.statusPembayaran = statusPembayaran;
    adrTiket node = alokasiTiket(transaksi);
    insertBST(T, node);
    cout << endl;
    cout << "=== Transaksi Berhasil Disimpan ===" << endl;
    cout << "Nama Pembeli      : " << transaksi.namaPembeli << endl;
    cout << "Konser            : " << dipilih->info.namaKonser << " (" << transaksi.idKonser << ")" << endl;
    cout << "Kategori          : " << namaKategori << endl;
    cout << "Jumlah Tiket      : " << transaksi.jumlahTiket << endl;
    cout << "Total Harga       : Rp" << transaksi.totalHarga << endl;
    cout << "Status Pembayaran : " << transaksi.statusPembayaran << endl;
}
void tampilKonserTertinggi(ListKonser LK, BST T) {
    if (isemptyKonser(LK)) {
        cout << "Data konser kosong." << endl;
        return;
    }
    if (T.root == nullptr) {
        cout << "Belum ada transaksi penjualan tiket." << endl;
        return;
    }
    adrKonser k = LK.first;
    adrKonser konserTerlaris = nullptr;
    adrKonser konserPendapatanTertinggi = nullptr;
    int maxTiket = -1;
    int maxPendapatan = -1;
    while (k != nullptr) {
        int terjual = hitungTiketTerjualKonser(T.root, k->info.idKonser);
        int pendapatan = hitungPendapatanKonser(T.root, k->info.idKonser);
        if (terjual > maxTiket) {
            maxTiket = terjual;
            konserTerlaris = k;
        }
        if (pendapatan > maxPendapatan) {
            maxPendapatan = pendapatan;
            konserPendapatanTertinggi = k;
        }
        k = k->next;
    }
    cout << "=== Konser Penjualan & Pendapatan Tertinggi ===" << endl;
    if (konserTerlaris != nullptr) {
        cout << "Tiket Terjual Tertinggi : [" << konserTerlaris->info.idKonser << "] "
             << konserTerlaris->info.namaKonser
             << " (" << maxTiket << " tiket)" << endl;
    }
    if (konserPendapatanTertinggi != nullptr) {
        cout << "Pendapatan Tertinggi    : [" << konserPendapatanTertinggi->info.idKonser << "] "
             << konserPendapatanTertinggi->info.namaKonser
             << " (Rp" << maxPendapatan << ")" << endl;
    }
}
void tampilTotalTransaksiAplikasi(BST T) {
    int totalTransaksi = 0;
    int totalTiket = 0;
    int totalPendapatan = 0;
    hitungStatistikAplikasi(T.root, totalTransaksi, totalTiket, totalPendapatan);
    cout << "=== Total Transaksi Aplikasi ===" << endl;
    cout << "Total Jumlah Transaksi : " << totalTransaksi << endl;
    cout << "Total Tiket Terjual    : " << totalTiket << endl;
    cout << "Total Pendapatan       : Rp" << totalPendapatan << endl;
}