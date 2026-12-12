#include "mll.h"
#include <iomanip>

//CHILD (BAIGAN PRAWIRA)
void createListCabor(ListCabor &LC) {
    LC.first = NULL;
}

adrCabor createElmCabor(InfoCabor x) {
    adrCabor C = new ElmCabor;
    C->info = x;
    C->next = NULL;
    return C;
}

bool insertLastCabor(ListCabor &LC, adrCabor C) {
    if (findCabor(LC, C->info.kode) != NULL) {
        return false;
    }
    if (LC.first == NULL) {
        LC.first = C;
    } else {
        adrCabor Q = LC.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = C;
    }
    return true;
}

bool deleteCabor(ListNegara &LN, ListCabor &LC, string kode) {
    adrCabor C = LC.first;
    adrCabor prec = NULL;
    
    while (C != NULL && C->info.kode != kode) {
        prec = C;
        C = C->next;
    }
    
    if (C == NULL) {
        return false;
    }
    
    
    adrNegara P = LN.first;
    while (P != NULL) {
        adrRelasi R = P->relasi;
        adrRelasi precR = NULL;
        while (R != NULL) {
            if (R->cabor == C) {
                adrRelasi hapus = R;
                R = R->next;
                if (precR == NULL) {
                    P->relasi = R;
                } else {
                    precR->next = R;
                }
                delete hapus;
            } else {
                precR = R;
                R = R->next;
            }
        }
        P = P->next;
    }
    
   
    if (prec == NULL) {
        LC.first = C->next;
    } else {
        prec->next = C->next;
    }
    delete C;
    return true;
}

adrCabor findCabor(ListCabor LC, string kode) {
    adrCabor C = LC.first;
    while (C != NULL) {
        if (C->info.kode == kode) {
            return C;
        }
        C = C->next;
    }
    return NULL;
}

void showAllCabor(ListCabor LC) {
    if (LC.first == NULL) {
        cout << " (List cabang olahraga kosong)" << endl;
        return;
    }
    
    cout << left << setw(5) << "No" << setw(8) << "Kode" << setw(20) << "Cabang Olahraga"
         << setw(15) << "Durasi (hari)" << endl;
    cout << string(48, '-') << endl;
    
    int no = 1;
    adrCabor C = LC.first;
    while (C != NULL) {
        cout << left << setw(5) << no << setw(8) << C->info.kode << setw(20) << C->info.nama
             << setw(15) << C->info.durasiHari << endl;
        no++;
        C = C->next;
    }
}