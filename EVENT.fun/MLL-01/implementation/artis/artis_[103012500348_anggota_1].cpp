#include "../../header/artis.h"


bool isEmptyArtis(ListArtis LA)
{
    return (LA.first == NULL);
}

void createListArtis(ListArtis &LA)
{
    LA.first = NULL;
}

adrArtis alokasiArtis(infotype_artis x)
{
    adrArtis P = new ElmArtis;
    P->info = x;
    P->next = NULL;
    return P;
}
void dealokasiArtis(adrArtis &P)
{
    if (P != NULL)
    {
        P->next = NULL;
        delete P;
        P = NULL;
    }
}

adrArtis findArtis(ListArtis LA, string idArtis)
{
    adrArtis P = LA.first;
    while (P != NULL)
    {
        if (P->info.idArtis == idArtis)
        {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void insertFirstArtis(ListArtis &LA, adrArtis P)
{
    P->next = LA.first;
    LA.first = P;
}

void insertAfterArtis(ListArtis &LA, adrArtis Prec, adrArtis P)
{
    if (Prec != NULL)
    {
        P->next = Prec->next;
        Prec->next = P;
    }
}

void insertLastArtis(ListArtis &LA, adrArtis P)
{
    if (isEmptyArtis(LA))
    {
        LA.first = P;
    }
    else
    {
        adrArtis Q = LA.first;
        while (Q->next != NULL)
        {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void deleteFirstArtis(ListArtis &LA, adrArtis &P)
{
    if (isEmptyArtis(LA))
    {
        P = NULL;
    }
    else if (LA.first->next == NULL) // hanya 1 elemen
    {
        P = LA.first;
        LA.first = NULL;
    }
    else
    {
        P = LA.first;
        LA.first = LA.first->next;
        P->next = NULL;
    }
}

void deleteLastArtis(ListArtis &LA, adrArtis &P)
{
    if (isEmptyArtis(LA))
    {
        P = NULL;
    }
    else if (LA.first->next == NULL) // hanya 1 elemen
    {
        P = LA.first;
        LA.first = NULL;
    }
    else
    {
        adrArtis Q = LA.first;
        while (Q->next->next != NULL)
        {
            Q = Q->next;
        }
        P = Q->next;
        Q->next = NULL;
    }
}

void deleteAfterArtis(ListArtis &LA, adrArtis Prec, adrArtis &P)
{
    if (Prec == NULL || Prec->next == NULL)
    {
        P = NULL;
    }
    else
    {
        P = Prec->next;
        Prec->next = P->next;
        P->next = NULL;
    }
}

void printInfoArtis(ListArtis LA)
{
    if (isEmptyArtis(LA))
    {
        cout << "[List Artis Kosong]" << endl;
    }
    else
    {
        adrArtis P = LA.first;
        cout << "================ DAFTAR ARTIS ================" << endl;
        while (P != NULL)
        {
            cout << "ID Artis    : " << P->info.idArtis << endl;
            cout << "Nama Artis  : " << P->info.namaArtis << endl;
            cout << "Genre Musik : " << P->info.genreMusik << endl;
            cout << "Asal        : " << P->info.asal << endl;
            cout << "---------------------------------------------" << endl;
            P = P->next;
        }
    }
}


void createDataArtis(infotype_artis &x)
{
    cout << "Masukkan ID Artis    : ";
    cin >> x.idArtis;
    cout << "Masukkan Nama Artis  : ";
    cin >> x.namaArtis;
    cout << "Masukkan Genre Musik : ";
    cin >> x.genreMusik;
    cout << "Masukkan Asal Artis  : ";
    cin >> x.asal;
}

//nanti kalo input jangan lupa yaa spasinya diganti _, contoh sheila on 7 jadi sheila_on_7 ingat2 takut lupa wkwkwk