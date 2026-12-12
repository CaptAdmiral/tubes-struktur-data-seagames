#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

/* ==============================================================
SEA GAMES MANAGER - MULTI LINKED LIST TIPE A
Parent : Negara peserta (Single Linked List)
Child  : Cabang olahraga (Single Linked List)
Relasi : Daftar cabor yang diikuti suatu negara (Single Linked List, berada di dalam parent)
============================================================== */

// BAGIAN CHILD
struct InfoCabor {
    string kode;      
    string nama;      
    int durasiHari;   
};

typedef struct ElmCabor *adrCabor;

struct ElmCabor {
    InfoCabor info;
    adrCabor next;
};

struct ListCabor {
    adrCabor first;
};




//BAGIAN RELASI
typedef struct ElmRelasi *adrRelasi;

struct ElmRelasi {
    adrRelasi next;   
    adrCabor cabor;   
};




// BAGIAN PARENT
struct InfoNegara {
    string kode;      
    string nama;     
    int emas;
    int perak;
    int perunggu;
};

typedef struct ElmNegara *adrNegara;

struct ElmNegara {
    InfoNegara info;
    adrRelasi relasi; 
    adrNegara next;   
};

struct ListNegara {
    adrNegara first;
};





//PARENT (BAGIAN ALFIAN)
//spesifikasi (a,d,g,j)
void createListNegara(ListNegara &LN);
adrNegara createElmNegara(InfoNegara x);
bool insertLastNegara(ListNegara &LN, adrNegara P); 
bool deleteNegara(ListNegara &LN, string kode);     
adrNegara findNegara(ListNegara LN, string kode);  
void showAllNegara(ListNegara LN);                 

//CHILD (BAGIAN PRAWIRA)
//spesifikasi (b,e,h,k)
void createListCabor(ListCabor &LC);
adrCabor createElmCabor(InfoCabor x);
bool insertLastCabor(ListCabor &LC, adrCabor C);                
bool deleteCabor(ListNegara &LN, ListCabor &LC, string kode);   
adrCabor findCabor(ListCabor LC, string kode);                  
void showAllCabor(ListCabor LC);         


//RELASI
//spesifikasi (c,f,i,s)
void insertRelasi(ListNegara &LN, ListCabor LC, string kodeNegara, string kodeCabor);
void deleteRelasi(ListNegara &LN, string kodeNegara, string kodeCabor);
adrRelasi findRelasi(ListNegara LN, string kodeNegara, string kodeCabor);
void editRelasi(ListNegara &LN, ListCabor LC, string kodeNegara, string kodeCaborLama, string kodeCaborBaru);

//spesifikasi (l,m,n,o)
void showCaborDariNegara(ListNegara LN, string kodeNegara);
void showSemuaNegaraDanCabor(ListNegara LN);
void showSemuaCaborDanNegara(ListNegara LN, ListCabor LC);
void showNegaraDariCabor(ListNegara LN, string kodeCabor);

//spesifikasi (p,q,r)
void countCaborTiapNegara(ListNegara LN);
void countNegaraDiCabor(ListNegara LN, string kodeCabor);
void countCaborTanpaRelasi(ListNegara LN, ListCabor LC);

#endif 