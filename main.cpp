#include "mll.h"
#include <limits>

void isiDataAwal(ListNegara &LN, ListCabor &LC) {
    InfoNegara n[5] = {
        {"N01", "Indonesia", 91, 111, 131},
        {"N02", "Thailand", 233, 154, 108},
        {"N03", "Vietnam", 87, 81, 110},
        {"N04", "Malaysia", 57, 57, 117},
        {"N05", "Singapore", 52, 61, 87}
    };
    for (int i = 0; i < 5; i++) {
        insertLastNegara(LN, createElmNegara(n[i]));
    }

    InfoCabor c[5] = {
        {"C01", "Renang", 6},
        {"C02", "Atletik", 5},
        {"C03", "Sepak Bola", 14},
        {"C04", "Pencak Silat", 4},
        {"C05", "Bulu Tangkis", 6}
    };
    for (int i = 0; i < 5; i++) {
        insertLastCabor(LC, createElmCabor(c[i]));
    }
}
// untuk inputan spasi
string bacaTeks(const string &label) {
    string s;
    cout << label;
    getline(cin, s);
    return s;
}
// untuk inputan koreksi angka
int bacaInt(const string &label) {
    int x;
    cout << label;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input harus angka. Ulangi: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

void menuNegara(ListNegara &LN) {
    int p;
    do {
        cout << "\n=== KELOLA LIST PARENT (NEGARA) ===" << endl;
        cout << "1. Insert negara\n2. Delete negara\n3. Find negara\n4. Show all negara\n0. Kembali" << endl;
        p = bacaInt("Pilih: ");
        
        //pilihan 1
        if (p == 1) {
            InfoNegara x;
            x.kode = bacaTeks("Kode negara : ");
            x.nama = bacaTeks("Nama negara : ");
            x.emas = bacaInt("Medali emas : ");
            x.perak = bacaInt("Medali perak : ");
            x.perunggu = bacaInt("Medali perunggu: ");
            if (insertLastNegara(LN, createElmNegara(x))) 
                cout << "Negara berhasil ditambahkan." << endl;
            else 
                cout << "Gagal: kode negara sudah ada." << endl;
        } 
        //piihan 2
        else if (p == 2) {
            string k = bacaTeks("Kode negara yang dihapus: ");
            if (deleteNegara(LN, k)) 
                cout << "Negara beserta relasinya berhasil dihapus." << endl;
            else 
                cout << "Kode negara tidak ditemukan." << endl;
        } 
        //pilihan 3
        else if (p == 3) {
            string k = bacaTeks("Kode negara yang dicari: ");
            adrNegara P = findNegara(LN, k);
            if (P != NULL) {
                cout << "Ditemukan: " << P->info.nama << " | Emas " << P->info.emas
                     << ", Perak " << P->info.perak << ", Perunggu " << P->info.perunggu << endl;
            } else {
                cout << "Kode negara tidak ditemukan." << endl;
            }
        } 
        else if (p == 4) {
            showAllNegara(LN);
        }
    } while (p != 0);
}

void menuCabor(ListNegara &LN, ListCabor &LC) {
    int p;
    do {
        cout << "\n=== KELOLA LIST CHILD (CABANG OLAHRAGA) ===" << endl;
        cout << "1. Insert cabor\n2. Delete cabor\n3. Find cabor\n4. Show all cabor\n0. Kembali" << endl;
        p = bacaInt("Pilih: ");
        
        if (p == 1) {
            InfoCabor x;
            x.kode = bacaTeks("Kode cabor : ");
            x.nama = bacaTeks("Nama cabor : ");
            x.durasiHari = bacaInt("Durasi (hari) : ");
            if (insertLastCabor(LC, createElmCabor(x))) 
                cout << "Cabor berhasil ditambahkan." << endl;
            else 
                cout << "Gagal: kode cabor sudah ada." << endl;
        } 
        else if (p == 2) {
            string k = bacaTeks("Kode cabor yang dihapus: ");
            if (deleteCabor(LN, LC, k)) 
                cout << "Cabor beserta relasinya berhasil dihapus." << endl;
            else 
                cout << "Kode cabor tidak ditemukan." << endl;
        } 
        else if (p == 3) {
            string k = bacaTeks("Kode cabor yang dicari: ");
            adrCabor C = findCabor(LC, k);
            if (C != NULL) {
                cout << "Ditemukan: " << C->info.nama << " | " << C->info.durasiHari << " hari" << endl;
            } else {
                cout << "Kode cabor tidak ditemukan." << endl;
            }
        } 
        else if (p == 4) {
            showAllCabor(LC);
        }
    } while (p != 0);
}

// ==========================================
// 1. SUB-MENU MODIFIKASI RELASI (c, f, i, s)
// ==========================================
void subMenuModifikasi(ListNegara &LN, ListCabor &LC) {
    int p;
    do {
        cout << "\n--- MENU MODIFIKASI RELASI ---" << endl;
        cout << "1. Insert Relasi (c)\n";
        cout << "2. Delete Relasi (f)\n";
        cout << "3. Find Relasi (i)\n";
        cout << "4. Edit Relasi (s)\n";
        cout << "0. Kembali" << endl;
        p = bacaInt("Pilih: ");
        
        string kN, kC, kCOld, kCNew;
        
        // Jika user memilih menu 1-4, tampilkan dulu list-nya
        if (p >= 1 && p <= 4) {
            cout << "\n";
            showAllNegara(LN); // Tampilkan List Negara
            cout << "\n";
            showAllCabor(LC);  // Tampilkan List Cabor
            cout << "\n";
        }

        switch(p) {
            case 1: 
                kN = bacaTeks("Kode Negara (contoh N01): "); 
                kC = bacaTeks("Kode Cabor (contoh C01) : ");
                insertRelasi(LN, LC, kN, kC); 
                break;
            case 2: 
                kN = bacaTeks("Kode Negara yang dihapus relasinya: "); 
                kC = bacaTeks("Kode Cabor yang dihapus relasinya : ");
                deleteRelasi(LN, kN, kC); 
                break;
            case 3: 
                kN = bacaTeks("Kode Negara: "); 
                kC = bacaTeks("Kode Cabor : ");
                if (findRelasi(LN, kN, kC) != NULL) 
                    cout << ">> Relasi ditemukan.\n";
                else 
                    cout << ">> Relasi tidak ditemukan.\n"; 
                break;
            case 4: 
                kN = bacaTeks("Kode Negara    : "); 
                kCOld = bacaTeks("Kode Cabor Lama: "); 
                kCNew = bacaTeks("Kode Cabor Baru: ");
                editRelasi(LN, LC, kN, kCOld, kCNew); 
                break;
        }
    } while (p != 0);
}

// ==========================================
// 2. SUB-MENU TAMPILAN (l, m, n, o)
// ==========================================
void subMenuShow(ListNegara &LN, ListCabor &LC) {
    int p;
    do {
        cout << "\n--- MENU TAMPILAN RELASI ---" << endl;
        cout << "1. Show Cabor dari Negara tertentu (l)\n";
        cout << "2. Show Semua Negara + Cabor (m)\n";
        cout << "3. Show Semua Cabor + Negara (n)\n";
        cout << "4. Show Negara dari Cabor tertentu (o)\n";
        cout << "0. Kembali" << endl;
        p = bacaInt("Pilih: ");
        
        string kN, kC;
        switch(p) {
            case 1: 
                cout << "\n";
                showAllNegara(LN); // Hanya butuh list Negara
                cout << "\n";
                kN = bacaTeks("Masukkan Kode Negara: "); 
                showCaborDariNegara(LN, kN); 
                break;
            case 2: 
                showSemuaNegaraDanCabor(LN); 
                break;
            case 3: 
                showSemuaCaborDanNegara(LN, LC); 
                break;
            case 4: 
                cout << "\n";
                showAllCabor(LC); // Hanya butuh list Cabor
                cout << "\n";
                kC = bacaTeks("Masukkan Kode Cabor: "); 
                showNegaraDariCabor(LN, kC); 
                break;
        }
    } while (p != 0);
}

// ==========================================
// 3. SUB-MENU PENGHITUNGAN (p, q, r)
// ==========================================
void subMenuCount(ListNegara &LN, ListCabor &LC) {
    int p;
    do {
        cout << "\n--- MENU PENGHITUNGAN RELASI ---" << endl;
        cout << "1. Count Cabor tiap Negara (p)\n";
        cout << "2. Count Negara di Cabor tertentu (q)\n";
        cout << "3. Count Cabor tanpa Relasi (r)\n";
        cout << "0. Kembali" << endl;
        p = bacaInt("Pilih: ");
        
        string kC;
        switch(p) {
            case 1: 
                countCaborTiapNegara(LN); 
                break;
            case 2: 
                cout << "\n";
                showAllCabor(LC); // Tampilkan list Cabor sebelum mencari
                cout << "\n";
                kC = bacaTeks("Masukkan Kode Cabor: "); 
                countNegaraDiCabor(LN, kC); 
                break;
            case 3: 
                countCaborTanpaRelasi(LN, LC); 
                break;
        }
    } while (p != 0);
}

// ==========================================
// MENU UTAMA RELASI (Memanggil 3 Sub-Menu)
// ==========================================
void menuRelasi(ListNegara &LN, ListCabor &LC) {
    int p;
    do {
        cout << "\n=== KELOLA RELASI & LAPORAN ===" << endl;
        cout << "1. Modifikasi Relasi (Insert, Delete, Find, Edit)" << endl;
        cout << "2. Tampilkan Data (Show)" << endl;
        cout << "3. Hitung Statistik (Count)" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        p = bacaInt("Pilih: ");
        
        switch(p) {
            case 1: 
                subMenuModifikasi(LN, LC); 
                break;
            case 2: 
                subMenuShow(LN, LC); 
                break;
            case 3: 
                subMenuCount(LN, LC); 
                break;
        }
    } while (p != 0);
}

int main() {
    ListNegara LN;
    ListCabor LC;
    
    createListNegara(LN);
    createListCabor(LC);
    isiDataAwal(LN, LC);
    
    int pilih;
    do {
        cout << "\n===== SEA GAMES MANAGER (MLL TIPE A) =====" << endl;
        cout << "1. Kelola List Parent (Negara)" << endl;
        cout << "2. Kelola List Child (Cabang Olahraga)" << endl;
        cout << "3. Kelola Relasi" << endl;
        cout << "0. Keluar" << endl;
        pilih = bacaInt("Pilih: ");
        
        if (pilih == 1) 
            menuNegara(LN);
        else if (pilih == 2) 
            menuCabor(LN, LC);
        else if (pilih == 3) 
            menuRelasi(LN, LC);
            
    } while (pilih != 0);
    
    cout << "Program selesai." << endl;
    return 0;
}