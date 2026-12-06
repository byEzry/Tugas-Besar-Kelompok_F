

#ifndef INTERFACE_H_INCLUDED
#define INTERFACE_H_INCLUDED
#include "MLL-01/header/penampilan.h"
#include "MLL-01/header/konser.h"
#include "BST/header/TIKET_BST.h"

void menu(ListKonser &LK, ListArtis &LA, BST &T);
void menuFiturUmum(ListKonser &LK, ListArtis &LA, BST &T);
void menuFiturUmumPenampilan(ListKonser &LK, ListArtis &LA, BST &T);
void menuFiturUmumKonser(ListKonser &LK, ListArtis &LA, BST &T);
void menuFiturUmumArtis(ListKonser &LK, ListArtis &LA, BST &T);
void menuFiturUmumPenjualan(ListKonser &LK, ListArtis &LA, BST &T);
void menuFiturKhusus(ListKonser &LK, ListArtis &LA, BST &T);
void menuFiturBonus(ListKonser &LK, ListArtis &LA, BST &T);

#endif // INTERFACE_H_INCLUDED