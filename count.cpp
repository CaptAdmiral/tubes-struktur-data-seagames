#include "mll.h"

void countCaborTiapNegara(ListNegara LN) {
    adrNegara P = LN.first;
    cout << "\n--- Jumlah Cabor tiap Negara ---\n";
    while (P != NULL) {
        int count = 0;
        adrRelasi R = P->relasi;
        while (R != NULL) { count++; R = R->next; }
        cout << P->info.nama << " : " << count << " Cabor\n";
        P = P->next;
    }
}


void countNegaraDiCabor(ListNegara LN, string kodeCabor) {
    int count = 0;
    adrNegara P = LN.first;
    while (P != NULL) {
        adrRelasi R = P->relasi;
        while (R != NULL) {
            if (R->cabor->info.kode == kodeCabor) count++;
            R = R->next;
        }
        P = P->next;
    }
    cout << "Jumlah Negara di Cabor " << kodeCabor << " : " << count << "\n";
}


void countCaborTanpaRelasi(ListNegara LN, ListCabor LC) {
    int count = 0;
    adrCabor C = LC.first;
    while (C != NULL) {
        bool punyaRelasi = false;
        adrNegara P = LN.first;
        while (P != NULL && !punyaRelasi) {
            adrRelasi R = P->relasi;
            while (R != NULL) {
                if (R->cabor == C) { punyaRelasi = true; break; }
                R = R->next;
            }
            P = P->next;
        }
        if (!punyaRelasi) count++;
        C = C->next;
    }
    cout << "Jumlah Cabor tanpa relasi : " << count << "\n";
}