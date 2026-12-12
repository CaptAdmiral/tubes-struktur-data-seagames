#include "mll.h"
#include <iomanip>

// (l) Show Cabor dari Negara tertentu
void showCaborDariNegara(ListNegara LN, string kodeNegara) {
    adrNegara P = findNegara(LN, kodeNegara);
    if (P == NULL) { cout << "Negara tidak ditemukan.\n"; return; }
    
    cout << "\nCabor yang diikuti " << P->info.nama << ":\n";
    adrRelasi R = P->relasi;
    if (R == NULL) cout << " (Belum ada)\n";
    while (R != NULL) {
        cout << " - " << R->cabor->info.nama << " (" << R->cabor->info.durasiHari << " hari)\n";
        R = R->next;
    }
}

// (m) Show semua Parent + Child
void showSemuaNegaraDanCabor(ListNegara LN) {
    adrNegara P = LN.first;
    cout << "\n--- Laporan Negara & Cabor ---\n";
    while (P != NULL) {
        cout << "[" << P->info.kode << "] " << P->info.nama << ":\n";
        adrRelasi R = P->relasi;
        if (R == NULL) cout << "  (Tidak mengikuti cabor apa pun)\n";
        while (R != NULL) {
            cout << "  - " << R->cabor->info.nama << "\n";
            R = R->next;
        }
        P = P->next;
    }
}

// (n) Show Child + Parent (10 Poin)
void showSemuaCaborDanNegara(ListNegara LN, ListCabor LC) {
    adrCabor C = LC.first;
    cout << "\n--- Laporan Cabor & Negara ---\n";
    while (C != NULL) {
        cout << "[" << C->info.kode << "] " << C->info.nama << " diikuti oleh:\n";
        
        adrNegara P = LN.first;
        bool ada = false;
        while (P != NULL) {
            adrRelasi R = P->relasi;
            while (R != NULL) {
                if (R->cabor == C) {
                    cout << "  - " << P->info.nama << "\n";
                    ada = true;
                }
                R = R->next;
            }
            P = P->next;
        }
        if (!ada) cout << "  (Tidak ada negara yang mengikuti)\n";
        C = C->next;
    }
}

// (o) Show Parent dari Child tertentu
void showNegaraDariCabor(ListNegara LN, string kodeCabor) {
    cout << "\nNegara yang mengikuti cabor " << kodeCabor << ":\n";
    adrNegara P = LN.first;
    bool ada = false;
    while (P != NULL) {
        adrRelasi R = P->relasi;
        while (R != NULL) {
            if (R->cabor->info.kode == kodeCabor) {
                cout << " - " << P->info.nama << "\n";
                ada = true;
            }
            R = R->next;
        }
        P = P->next;
    }
    if (!ada) cout << " (Tidak ada)\n";
}