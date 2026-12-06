#include <iostream>
#include "interface.h"
#include "dummy.h"

using namespace std;

int main()

{
    ListKonser LK = {};
    ListArtis LA = {};
    BST T = {};

    createListKonser(LK);
    createListArtis(LA);
    createBST(T);

    dummyKonser(LK);
    dummyArtis(LA);
    dummyPenampilan(LK, LA);
    dummyPenjualan(T);

    menu(LK, LA, T);

    return 0;
}