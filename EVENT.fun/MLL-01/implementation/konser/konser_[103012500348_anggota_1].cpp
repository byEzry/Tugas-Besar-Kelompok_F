
#include "../../header/konser.h"

bool isemptyKonser(ListKonser LK){
    return LK.first == nullptr && LK.last == nullptr;
}

void createListKonser(ListKonser &LK){
    LK.first = nullptr;
	LK.last = nullptr;
}

adrKonser alokasiKonser(infotype_konser x){
    adrKonser p;

	p = new elmlistKonser;
	p->info = x;
	p->next = nullptr;
	p->prev = nullptr;
	return p;
}

void dealokasiKonser(adrKonser &p){
    delete p;
    p = nullptr;
}

adrKonser findKonserById(ListKonser LK, string idKonser){
    adrKonser p = LK.first;
	while (p != nullptr){
		if (p->info.idKonser == idKonser){
			return p;
		}
		p = p->next;
	}
    return nullptr;
}

void insertfirst(ListKonser &LK, adrKonser p){
    if (isemptyKonser(LK)){
        LK.first = p;
        LK.last = p;
    } else {
        p->next = LK.first;
        LK.first = p;
        p->next->prev = p;
    }
}

void insertlast(ListKonser &LK, adrKonser p){
    if (isemptyKonser(LK)){
        LK.first = p;
        LK.last = p;
    } else {
        p->prev = LK.last;
        LK.last = p;
        p->prev->next = p;
    }
}

void insertafter(ListKonser &LK, adrKonser p, adrKonser prec){
    p->next = prec->next;
    p->prev = prec;
    if (prec->next != nullptr){
        p->next->prev = p;
    } else {
        LK.last = p;
    }
    p->next->prev = p;
}

void deletefirst(ListKonser &LK, adrKonser &p){
    if (isemptyKonser(LK)){
        p = nullptr;
    } else if (LK.first == LK.last){
        p = LK.first;
        LK.first = nullptr;
        LK.last = nullptr;
    } else {
        p = LK.first;
        LK.first = p->next;
        LK.first->prev = nullptr;
        p->next = nullptr;
    }
}

void deletelast(ListKonser &LK, adrKonser &p){
    if (isemptyKonser(LK)){
        p = nullptr;
    } else if (LK.first == LK.last){
        p = LK.first;
        LK.first = nullptr;
        LK.last = nullptr;
    } else {
        p = LK.last;
        LK.last = p->prev;
        LK.last->next = nullptr;
        p->prev = nullptr;
    }
}

void deleteafter(ListKonser &LK, adrKonser &p, adrKonser prec){
    p = prec->next;
    prec->next = p->next;
    p->next->prev = prec;
    p->prev = nullptr;
    p->next = nullptr;
}

void printInfoKonser(ListKonser LK){
    adrKonser p = LK.first;
    if (isemptyKonser(LK)){
        cout << "List konser kosong" << endl;
    } else {
        int i = 1;
        while (p != NULL) {
            cout << i++ << ". [" << p->info.idKonser << "] " << p->info.namaKonser << endl;
            cout << "Tanggal : " << p->info.tanggal << endl;
            cout << "Harga Satuan : Rp" << p->info.hargaSatuan << endl;
            cout << "Kapasitas : " << p->info.kapasitas << endl;
            cout << "Daftar Penampilan:" << endl;
            printInfoPenampilan(p->penampilan);
            p = p->next;
        }
    }
}

bool isArtisReferenced(ListKonser LK, adrArtis pArtis){
    if (pArtis == NULL) {
        return false;
    }
    adrKonser k = LK.first;
    while (k != NULL) {
        adrPenampilan e = k->penampilan.first;
        while (e != NULL) {
            if (e->artis == pArtis) {
                return true;
            }
            e = e->next;
        }
        k = k->next;
    }
    return false;
}

void createDataKonser(ListKonser &LK, ListArtis &LA){
    infotype_konser dataKonser;
    cout << "ID Konser : ";
    getline(cin >> ws, dataKonser.idKonser);
    cout << "Nama Konser : ";
    getline(cin >> ws, dataKonser.namaKonser);
    cout << "Tanggal : ";
    getline(cin >> ws, dataKonser.tanggal);
    cout << "Harga Satuan : ";
    cin >> dataKonser.hargaSatuan;
    cout << "Kapasitas : ";
    cin >> dataKonser.kapasitas;
    adrKonser k = alokasiKonser(dataKonser);
    int jumlahPenampilan;
    cout << "Jumlah penampilan dalam konser ini: ";
    cin >> jumlahPenampilan;
    for (int i = 0; i < jumlahPenampilan; i++) {
        cout << "--- Penampilan ke-" << (i + 1) << " ---" << endl;
        createDataPenampilan(k->penampilan, LA);
    }
    insertlast(LK, k);
}