#ifndef DUMMY_H_INCLUDED
#define DUMMY_H_INCLUDED

#include "MLL-01/header/artis.h"
#include "MLL-01/header/penampilan.h"
#include "MLL-01/header/konser.h"
#include "BST/header/TIKET_BST.h"

void dummyKonser(ListKonser &LK);
void dummyArtis(ListArtis &LA);
void dummyPenampilan(ListKonser &LK, ListArtis &LA);
void dummyPenjualan(BST &T);
#endif // DUMMY_H_INCLUDED

