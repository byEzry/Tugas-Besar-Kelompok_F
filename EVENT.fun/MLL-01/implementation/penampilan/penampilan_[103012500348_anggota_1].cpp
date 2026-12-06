#include "../../header/penampilan.h"



bool isEmptyPenampilan(ListPenampilan LP) {
    return (LP.first == nullptr && LP.last == nullptr);
}

void createListPenampilan(ListPenampilan &LP) {
    LP.first = nullptr;
    LP.last = nullptr;
}


adrPenampilan alokasiPenampilan(infotype_penampilan x) {
    adrPenampilan p = new elmPenampilan;
    p->info = x;
    p->artis = nullptr;
    p->prev = nullptr;
    p->next = nullptr;
    return p;
}


void dealokasiPenampilan(adrPenampilan &p) {
    if (p != nullptr) {
        p->artis = nullptr;
        p->prev = nullptr;
        p->next = nullptr;
        delete p;
        p = nullptr;
    }
}


adrPenampilan findPenampilanByUrutan(ListPenampilan LP, int urutanTampil) {
    adrPenampilan p = LP.first;
    while (p != nullptr) {
        if (p->info.urutanTampil == urutanTampil) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}


void insertfirst(ListPenampilan &LP, adrPenampilan p) {
    if (isEmptyPenampilan(LP)) {
        LP.first = p;
        LP.last = p;
    } else {
        p->next = LP.first;
        LP.first->prev = p;
        LP.first = p;
    }
}


void insertlast(ListPenampilan &LP, adrPenampilan p) {
    if (isEmptyPenampilan(LP)) {
        LP.first = p;
        LP.last = p;
    } else {
        p->prev = LP.last;
        LP.last->next = p;
        LP.last = p;
    }
}


void insertafter(ListPenampilan &LP, adrPenampilan p, adrPenampilan prec) {
    if (prec != nullptr) {
        if (prec == LP.last) {
            insertlast(LP, p);
        } else {
            p->next = prec->next;
            p->prev = prec;
            prec->next->prev = p;
            prec->next = p;
        }
    }
}


void deletefirst(ListPenampilan &LP, adrPenampilan &p) {
    if (isEmptyPenampilan(LP)) {
        p = nullptr;
    } else if (LP.first == LP.last) {
        p = LP.first;
        LP.first = nullptr;
        LP.last = nullptr;
    } else {
        p = LP.first;
        LP.first = p->next;
        LP.first->prev = nullptr;
        p->next = nullptr;
    }
}

void deletelast(ListPenampilan &LP, adrPenampilan &p) {
    if (isEmptyPenampilan(LP)) {
        p = nullptr;
    } else if (LP.first == LP.last) {
        p = LP.last;
        LP.first = nullptr;
        LP.last = nullptr;
    } else {
        p = LP.last;
        LP.last = p->prev;
        LP.last->next = nullptr;
        p->prev = nullptr;
    }
}


void deleteafter(ListPenampilan &LP, adrPenampilan &p, adrPenampilan prec) {
    if (prec == nullptr || prec->next == nullptr) {
        p = nullptr;
    } else if (prec->next == LP.last) {
        deletelast(LP, p);
    } else {
        p = prec->next;
        prec->next = p->next;
        p->next->prev = prec;
        p->next = nullptr;
        p->prev = nullptr;
    }
}

void printInfoPenampilan(ListPenampilan LP) {
    if (isEmptyPenampilan(LP)) {
        cout << "(Belum ada penampilan)" << endl;
        return;
    }
    adrPenampilan p = LP.first;
    while (p != nullptr) {
        cout << "Urutan : " << p->info.urutanTampil
             << " | Honor: Rp" << p->info.honor;
        if (p->artis != nullptr) {
            cout << " | Artis: (" << p->artis->info.idArtis << ") " << p->artis->info.namaArtis;
        }
        cout << endl;
        p = p->next;
    }
}


void createDataPenampilan(ListPenampilan &LP, ListArtis &LA) {
    string idArtis;
    cout << "ID Artis yang tampil : ";
    getline(cin >> ws, idArtis);
    adrArtis pArtis = findArtis(LA, idArtis);
    if (pArtis == nullptr) {
        cout << "Artis belum terdaftar. Masukkan data artis baru:" << endl;
        infotype_artis dataArtis;
        dataArtis.idArtis = idArtis;
        cout << "Nama Artis  : ";
        getline(cin >> ws, dataArtis.namaArtis);
        cout << "Genre Musik : ";
        getline(cin >> ws, dataArtis.genreMusik);
        cout << "Asal        : ";
        getline(cin >> ws, dataArtis.asal);
        pArtis = alokasiArtis(dataArtis);
        insertLastArtis(LA, pArtis);
    }
    infotype_penampilan dataPenampilan;
    cout << "Urutan Tampil : ";
    cin >> dataPenampilan.urutanTampil;
    cout << "Honor         : ";
    cin >> dataPenampilan.honor;
    adrPenampilan p = alokasiPenampilan(dataPenampilan);
    p->artis = pArtis;
    insertlast(LP, p);
}