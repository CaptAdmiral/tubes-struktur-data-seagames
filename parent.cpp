#include "mll.h"
#include <iomanip>

//PARENT (BAGIAN ALFIAN)
void createListNegara(ListNegara &LN) {
    LN.first = NULL;
}

adrNegara createElmNegara(InfoNegara x) {
    adrNegara P = new ElmNegara;
    P->info = x;
    P->relasi = NULL;
    P->next = NULL;
    return P;
}

bool insertLastNegara(ListNegara &LN, adrNegara P) {
    if (findNegara(LN, P->info.kode) != NULL) {
        return false;
    }
    if (LN.first == NULL) {
        LN.first = P;
    } else {
        adrNegara Q = LN.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
    return true;
}

bool deleteNegara(ListNegara &LN, string kode) {
    adrNegara P = LN.first;
    adrNegara prec = NULL;
    
    //mencari elemen
    while (P != NULL && P->info.kode != kode) {
        prec = P;                 
        P = P->next;
    }
    //balik lagi
    if (P == NULL) {
        return false;
    }
    
     //mulai delete
    if (prec == NULL) {
        LN.first = P->next;  
    } else {
        prec->next = P->next;
    }
    
   //menghapus relasi
    adrRelasi R = P->relasi;
    while (R != NULL) {
        adrRelasi hapus = R;
        R = R->next;
        delete hapus;
    }
    
    delete P;
    return true;
}

adrNegara findNegara(ListNegara LN, string kode) {
    adrNegara P = LN.first;
    while (P != NULL) {
        if (P->info.kode == kode) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void showAllNegara(ListNegara LN) {
    if (LN.first == NULL) {
        cout << " (List negara kosong)" << endl;
        return;
    }
    
    cout << left << setw(5) << "No" << setw(8) << "Kode" << setw(16) << "Negara"
         << setw(7) << "Emas" << setw(7) << "Perak" << setw(10) << "Perunggu" << endl;
    cout << string(53, '-') << endl;
    
    int no = 1;
    adrNegara P = LN.first;
    while (P != NULL) {
        cout << left << setw(5) << no << setw(8) << P->info.kode << setw(16) << P->info.nama
             << setw(7) << P->info.emas << setw(7) << P->info.perak 
             << setw(10) << P->info.perunggu << endl;
        no++;
        P = P->next;
    }
}