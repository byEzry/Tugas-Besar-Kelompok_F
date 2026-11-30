#include "dummy.h"

void appendPenampilan(ListKonser &LK, ListArtis &LA, string idKonser, string idArtis, int urutanTampil, float honor) {
    adrKonser parent = findKonserById(LK, idKonser);
    adrArtis child = findArtis(LA, idArtis);
    if (parent != nullptr && child != nullptr) {
        infotype_penampilan info = {urutanTampil, honor};
        adrPenampilan node = alokasiPenampilan(info);
        node->artis = child;
        insertlast(parent->penampilan, node);
    }
}

PenjualanTiket makePenjualan(string namaPembeli, string idKonser, int jumlahTiket, int hargaSatuan, string statusPembayaran) {
    PenjualanTiket info;
    info.namaPembeli = namaPembeli;
    info.idKonser = idKonser;
    info.jumlahTiket = jumlahTiket;
    info.totalHarga = jumlahTiket * hargaSatuan;
    info.statusPembayaran = statusPembayaran;
    return info;
}

void dummyKonser(ListKonser &LK) {
    infotype_konser data[8] = {
        {"K001", "Soundfest Jakarta", "12-08-2026", 250000, 500},
        {"K002", "Bandung Indie Night", "20-08-2026", 150000, 300},
        {"K003", "Jazz Tepi Pantai", "05-09-2026", 350000, 250},
        {"K004", "Rock Nusantara", "18-09-2026", 200000, 400},
        {"K005", "Acoustic Sunset", "02-10-2026", 120000, 200},
        {"K006", "Surabaya Music Wave", "15-10-2026", 275000, 600},
        {"K007", "Yogya Rhythm Fest", "28-10-2026", 180000, 350},
        {"K008", "Bali Summer Beats", "10-11-2026", 400000, 450}
    };
    for (int i = 0; i < 8; i++) {
        adrKonser node = alokasiKonser(data[i]);
        insertlast(LK, node);
    }
}

void dummyArtis(ListArtis &LA) {
    infotype_artis data[8] = {
        {"A001", "Tulus", "Pop", "Bukittinggi"},
        {"A002", "Sheila on 7", "Pop Rock", "Yogyakarta"},
        {"A003", "Raisa", "R&B / Pop", "Jakarta"},
        {"A004", "Noah", "Alternative Rock", "Bandung"},
        {"A005", "Maliq & D'Essentials", "Jazz / Soul", "Jakarta"},
        {"A006", "Fourtwnty", "Indie Folk", "Jakarta"},
        {"A007", ".Feast", "Rock / Indie", "Jakarta"},
        {"A008", "Hindia", "Indie Pop", "Jakarta"}
    };
    for (int i = 0; i < 8; i++) {
        adrArtis node = alokasiArtis(data[i]);
        insertLastArtis(LA, node);
    }
}

void dummyPenampilan(ListKonser &LK, ListArtis &LA) {
    adrKonser parent = LK.first;
    while (parent != nullptr) {
        createListPenampilan(parent->penampilan);
        parent = parent->next;
    }

    appendPenampilan(LK, LA, "K001", "A001", 1, 80000000);
    appendPenampilan(LK, LA, "K001", "A002", 2, 120000000);
    appendPenampilan(LK, LA, "K001", "A003", 3, 95000000);
    appendPenampilan(LK, LA, "K002", "A006", 1, 60000000);
    appendPenampilan(LK, LA, "K002", "A002", 2, 100000000);
    appendPenampilan(LK, LA, "K002", "A004", 3, 110000000);
    appendPenampilan(LK, LA, "K003", "A005", 1, 85000000);
    appendPenampilan(LK, LA, "K003", "A001", 2, 90000000);
    appendPenampilan(LK, LA, "K004", "A007", 1, 70000000);
    appendPenampilan(LK, LA, "K004", "A004", 2, 115000000);
    appendPenampilan(LK, LA, "K004", "A002", 3, 105000000);
    appendPenampilan(LK, LA, "K005", "A003", 1, 75000000);
    appendPenampilan(LK, LA, "K005", "A006", 2, 65000000);
    appendPenampilan(LK, LA, "K006", "A004", 1, 120000000);
    appendPenampilan(LK, LA, "K006", "A008", 2, 85000000);
    appendPenampilan(LK, LA, "K007", "A002", 1, 130000000);
    appendPenampilan(LK, LA, "K007", "A008", 2, 80000000);
    appendPenampilan(LK, LA, "K008", "A005", 1, 95000000);
    appendPenampilan(LK, LA, "K008", "A003", 2, 100000000);
}

// void dummyPenjualan(BST &T) {
//     PenjualanTiket data[16] = {
//         makePenjualan("Andi Saputra", "K001", 5, 250000, "Lunas"),
//         makePenjualan("Budi Santoso", "K002", 2, 150000, "Lunas"),
//         makePenjualan("Citra Lestari", "K001", 8, 250000, "Lunas"),
//         makePenjualan("Dinda Putri", "K005", 1, 120000, "Pending"),
//         makePenjualan("Eko Pratama", "K003", 4, 350000, "Lunas"),
//         makePenjualan("Andi Saputra", "K004", 6, 200000, "Lunas"),
//         makePenjualan("Fajar Nugroho", "K003", 10, 350000, "Lunas"),
//         makePenjualan("Gita Permata", "K002", 3, 150000, "Pending"),
//         makePenjualan("Budi Santoso", "K004", 7, 200000, "Lunas"),
//         makePenjualan("Hana Wijaya", "K001", 9, 250000, "Lunas"),
//         makePenjualan("Irfan Hakim", "K006", 12, 275000, "Lunas"),
//         makePenjualan("Jessica Mila", "K007", 3, 180000, "Lunas"),
//         makePenjualan("Kevin Sanjaya", "K008", 6, 400000, "Pending"),
//         makePenjualan("Lestari Ayu", "K006", 2, 275000, "Lunas"),
//         makePenjualan("Muhammad Rizky", "K008", 15, 400000, "Lunas"),
//         makePenjualan("Nadia Safira", "K007", 4, 180000, "Lunas")
//     };
//     for (int i = 0; i < 16; i++) {
//         adrTiket node = alokasiTiket(data[i]);
//         insertBST(T, node);
//     }
// }

