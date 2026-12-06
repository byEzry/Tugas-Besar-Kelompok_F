

#ifndef KHUSUS_H_INCLUDED
#define KHUSUS_H_INCLUDED
#include "../../MLL-01/header/penampilan.h"
#include "../../MLL-01/header/konser.h"
#include "../../BST/header/TIKET_BST.h"

int hitungTiketTerjualKonser(adrTiket root, string idKonser);
int hitungPendapatanKonser(adrTiket root, string idKonser);
void hitungStatistikAplikasi(adrTiket root, int &totalTransaksi, int &totalTiket, int &totalPendapatan);
void beliTiket(ListKonser LK, BST &T);
void tampilKonserTertinggi(ListKonser LK, BST T);
void tampilTotalTransaksiAplikasi(BST T);

#endif // KHUSUS_H_INCLUDED