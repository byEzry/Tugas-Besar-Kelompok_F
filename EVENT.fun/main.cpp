#include <iostream>
#include "dummy.h"

using namespace std;

int main()
{
    cout << "====================================================" << endl;
    cout << "       TESTING MULTI LINKED LIST EVENT KONSER       " << endl;
    cout << "====================================================" << endl << endl;

    ListKonser LK;
    ListArtis LA;

    createListKonser(LK);
    createListArtis(LA);

    cout << "[1] Loading data dummy..." << endl;
    dummyKonser(LK);
    dummyArtis(LA);
    dummyPenampilan(LK, LA);
    cout << "    -> Data dummy Konser & Artis berhasil dimuat!\n" << endl;

    cout << "====================================================" << endl;
    cout << "               TEST DAFTAR ARTIS (CHILD)            " << endl;
    cout << "====================================================" << endl;
    printInfoArtis(LA);
    cout << endl;

    cout << "====================================================" << endl;
    cout << "       TEST DAFTAR KONSER & PENAMPILAN (MLL)        " << endl;
    cout << "====================================================" << endl;
    printInfoKonser(LK);
    cout << endl;

    cout << "====================================================" << endl;
    cout << "             SEMUA TES MLL BERHASIL!                " << endl;
    cout << "====================================================" << endl;

    return 0;
}