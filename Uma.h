#ifndef GRANDPRIX_H
#define GRANDPRIX_H

#include <string>
#include <vector>

using namespace std;

struct InfoRace {
    string idRace;
    string namaRace;
    string tipeJarak;
    int jarakMeter;
    string lintasan;
};

struct InfoUma {
    string idUma;
    string namaUma;
    string spesialisasiJarak;
    string spesialisasiLintasan;
    double ratingDasar;
};

struct NodeUma {
    InfoUma info;
    NodeUma* next;
};

struct NodeRace {
    InfoRace info;
    NodeUma* firstChild;
    NodeRace* next;
};

struct ListGrandPrix {
    NodeRace* first;
};

struct EntriKlasemen {
    string idUma;
    string namaUma;
    int totalPoin;
    int jumlahSeri;
    int jumlahMenang;
};

void createList(ListGrandPrix &L);
string keHurufKecil(string teks);
string getStatusSpecialty(InfoUma uma, InfoRace race);
double hitungRatingEfektif(InfoUma uma, InfoRace race);

NodeRace* createParent(InfoRace data);
void insertParent(ListGrandPrix &L, NodeRace* P);
NodeRace* findParent(ListGrandPrix L, string idRace);
bool deleteParent(ListGrandPrix &L, string idRace);
void printParent(ListGrandPrix L);

NodeUma* createChild(InfoUma data);
void insertChild(NodeRace* parent, NodeUma* C);
NodeUma* findChild(NodeRace* parent, string idUma);
bool deleteChild(NodeRace* parent, string idUma);
void printChild(NodeRace* parent);

void printAll(ListGrandPrix L);

vector<NodeUma*> urutkanPesertaRace(NodeRace* race);
void simulasiPodium(NodeRace* race);
void cariJadwalUma(ListGrandPrix L, string kataKunci);
void tampilkanKlasemenGrandPrix(ListGrandPrix L);

void muatDataAwal(ListGrandPrix &L);
void bersihkanMemori(ListGrandPrix &L);

#endif
