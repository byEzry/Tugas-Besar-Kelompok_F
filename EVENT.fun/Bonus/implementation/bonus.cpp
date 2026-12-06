#include "../header/bonus.h"
#include <cctype>

void tampilKonserArtisTerbanyak(ListKonser &LK, ListArtis &LA, BST &T)

{
    cout << "====================================================" << endl;
    cout << "         KONSER DENGAN JUMLAH ARTIS TERBANYAK       " << endl;
    cout << "====================================================" << endl;

    if (isemptyKonser(LK))
    {
        cout << "[Daftar konser masih kosong]" << endl;
        return;
    }

    int maxArtis = -1;
    adrKonser k = LK.first;
    while (k != nullptr)
    {
        int jumlah = 0;
        adrPenampilan p = k->penampilan.first;
        while (p != nullptr)
        {
            jumlah++;
            p = p->next;
        }

        if (jumlah > maxArtis)
        {
            maxArtis = jumlah;
        }
        k = k->next;
    }

    if (maxArtis <= 0)
    {
        cout << "[Belum ada artis yang terdaftar tampil di konser mana pun]" << endl;
        return;
    }

    cout << "Jumlah artis terbanyak: " << maxArtis << " artis\n" << endl;

    int no = 1;
    k = LK.first;
    while (k != nullptr)
    {
        int jumlah = 0;
        adrPenampilan p = k->penampilan.first;
        while (p != nullptr)
        {
            jumlah++;
            p = p->next;
        }

        if (jumlah == maxArtis)
        {
            cout << no++ << ". [" << k->info.idKonser << "] " << k->info.namaKonser << endl;
            cout << "   Tanggal      : " << k->info.tanggal << endl;
            cout << "   Harga Tiket  : Rp" << k->info.hargaSatuan << endl;
            cout << "   Kapasitas    : " << k->info.kapasitas << endl;
            cout << "   Daftar Artis : " << endl;

            p = k->penampilan.first;
            while (p != nullptr)
            {
                if (p->artis != nullptr)
                {
                    cout << "     - Urutan " << p->info.urutanTampil
                         << ": (" << p->artis->info.idArtis << ") "
                         << p->artis->info.namaArtis << endl;
                }
                p = p->next;
            }
            cout << "----------------------------------------------------" << endl;
        }
        k = k->next;
    }
}

void tampilArtisHonorTertinggiPerKonser(ListKonser &LK, ListArtis &LA, BST &T)

{
    cout << "====================================================" << endl;
    cout << "      ARTIS DENGAN HONOR TERTINGGI TIAP KONSER      " << endl;
    cout << "====================================================" << endl;

    if (isemptyKonser(LK))
    {
        cout << "[Daftar konser masih kosong]" << endl;
        return;
    }

    int no = 1;
    adrKonser k = LK.first;
    while (k != nullptr)
    {
        cout << no++ << ". [" << k->info.idKonser << "] " << k->info.namaKonser
             << " (" << k->info.tanggal << ")" << endl;

        if (isEmptyPenampilan(k->penampilan))
        {
            cout << "   -> Belum ada artis yang tampil pada konser ini." << endl;
        }
        else
        {
            float maxHonor = k->penampilan.first->info.honor;
            adrPenampilan p = k->penampilan.first->next;
            while (p != nullptr)
            {
                if (p->info.honor > maxHonor)
                {
                    maxHonor = p->info.honor;
                }
                p = p->next;
            }

            p = k->penampilan.first;
            while (p != nullptr)
            {
                if (p->info.honor == maxHonor)
                {
                    cout << "   -> Artis Honor Tertinggi : ";
                    if (p->artis != nullptr)
                    {
                        cout << "(" << p->artis->info.idArtis << ") "
                             << p->artis->info.namaArtis
                             << " [" << p->artis->info.genreMusik << "]";
                    }
                    else
                    {
                        cout << "(Data artis tidak ditemukan)";
                    }
                    cout << " | Honor: Rp" << (long long)p->info.honor << endl;
                }
                p = p->next;
            }
        }
        cout << "----------------------------------------------------" << endl;
        k = k->next;
    }
}

void tampilRiwayatPembeli(ListKonser &LK, ListArtis &LA, BST &T)

{
    cout << "====================================================" << endl;
    cout << "     RIWAYAT PEMBELIAN TIKET BERDASARKAN PEMBELI    " << endl;
    cout << "====================================================" << endl;

    if (isEmptyBST(T))
    {
        cout << "[Data transaksi penjualan tiket (BST) masih kosong]" << endl;
        return;
    }

    string namaCari;
    cout << "Masukkan Nama Pembeli : ";
    getline(cin >> ws, namaCari);
    cout << endl;

    int jumlahTransaksi = 0;
    int totalTiket = 0;
    int totalBayar = 0;

    adrTiket stackNode[1000];
    int top = -1;
    adrTiket curr = T.root;

    while (curr != nullptr || top >= 0)
    {
        while (curr != nullptr)
        {
            if (top < 999)
            {
                stackNode[++top] = curr;
            }
            curr = curr->left;
        }

        curr = stackNode[top--];

        bool cocok = (curr->info.namaPembeli.length() == namaCari.length());
        if (cocok)
        {
            for (int i = 0; i < (int)namaCari.length(); i++)
            {
                if (tolower((unsigned char)curr->info.namaPembeli[i]) != tolower((unsigned char)namaCari[i]))
                {
                    cocok = false;
                    break;
                }
            }
        }

        if (cocok)
        {
            jumlahTransaksi++;
            totalTiket += curr->info.jumlahTiket;
            totalBayar += curr->info.totalHarga;

            adrKonser k = findKonserById(LK, curr->info.idKonser);
            string namaKonser = (k != nullptr) ? k->info.namaKonser : "(Konser tidak ditemukan)";

            cout << jumlahTransaksi << ". Pembeli           : " << curr->info.namaPembeli << endl;
            cout << "   Konser            : [" << curr->info.idKonser << "] " << namaKonser << endl;
            cout << "   Jumlah Tiket      : " << curr->info.jumlahTiket << endl;
            cout << "   Total Harga       : Rp" << curr->info.totalHarga << endl;
            cout << "   Status Pembayaran : " << curr->info.statusPembayaran << endl;
            cout << "----------------------------------------------------" << endl;
        }

        curr = curr->right;
    }

    if (jumlahTransaksi == 0)
    {
        cout << "Tidak ditemukan riwayat pembelian tiket atas nama \"" << namaCari << "\"." << endl;
    }
    else
    {
        cout << "Ringkasan Pembelian (" << namaCari << "):" << endl;
        cout << "Total Transaksi : " << jumlahTransaksi << " kali" << endl;
        cout << "Total Tiket     : " << totalTiket << " tiket" << endl;
        cout << "Total Belanja   : Rp" << totalBayar << endl;
    }
}