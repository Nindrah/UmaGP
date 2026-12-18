#include "Uma.h"
#include <iostream>
#include <iomanip>
#include <cctype>
#include <cstdlib>

void createList(ListGrandPrix &L) {
    L.first = nullptr;
}

string keHurufKecil(string teks) {
    for (size_t i = 0; i < teks.length(); i++) {
        teks[i] = static_cast<char>(tolower(static_cast<unsigned char>(teks[i])));
    }
    return teks;
}

string getStatusSpecialty(InfoUma uma, InfoRace race) {
    bool jarakCocok = (keHurufKecil(uma.spesialisasiJarak) == keHurufKecil(race.tipeJarak));
    bool lintasanCocok = (keHurufKecil(uma.spesialisasiLintasan) == keHurufKecil(race.lintasan));

    if (jarakCocok && lintasanCocok) {
        return "OPTIMAL";
    } else if (jarakCocok || lintasanCocok) {
        return "ADAPTIF";
    } else {
        return "MISMATCH";
    }
}

double hitungRatingEfektif(InfoUma uma, InfoRace race) {
    string status = getStatusSpecialty(uma, race);
    if (status == "OPTIMAL") {
        return uma.ratingDasar * 1.00;
    } else if (status == "ADAPTIF") {
        return uma.ratingDasar * 0.85;
    } else {
        return uma.ratingDasar * 0.70;
    }
}

NodeRace* createParent(InfoRace data) {
    NodeRace* P = new NodeRace;
    P->info = data;
    P->firstChild = nullptr;
    P->next = nullptr;
    return P;
}

void insertParent(ListGrandPrix &L, NodeRace* P) {
    if (L.first == nullptr) {
        L.first = P;
    } else {
        NodeRace* curr = L.first;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = P;
    }
}

NodeRace* findParent(ListGrandPrix L, string idRace) {
    NodeRace* curr = L.first;
    string target = keHurufKecil(idRace);
    while (curr != nullptr) {
        if (keHurufKecil(curr->info.idRace) == target) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool deleteParent(ListGrandPrix &L, string idRace) {
    NodeRace* curr = L.first;
    NodeRace* prev = nullptr;
    string target = keHurufKecil(idRace);

    while (curr != nullptr && keHurufKecil(curr->info.idRace) != target) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        return false;
    }

    NodeUma* childCurr = curr->firstChild;
    while (childCurr != nullptr) {
        NodeUma* hapusChild = childCurr;
        childCurr = childCurr->next;
        delete hapusChild;
    }
    curr->firstChild = nullptr;

    if (prev == nullptr) {
        L.first = curr->next;
    } else {
        prev->next = curr->next;
    }

    delete curr;
    return true;
}

void printParent(ListGrandPrix L) {
    if (L.first == nullptr) {
        cout << "Belum ada seri balapan terdaftar.\n";
        return;
    }

    cout << "\n========================================================================\n";
    cout << left << setw(8) << "ID"
         << setw(26) << "Nama Seri Balapan"
         << setw(12) << "Jarak"
         << setw(10) << "Meter"
         << setw(10) << "Lintasan" << "\n";
    cout << "------------------------------------------------------------------------\n";

    NodeRace* curr = L.first;
    while (curr != nullptr) {
        cout << left << setw(8) << curr->info.idRace
             << setw(26) << curr->info.namaRace
             << setw(12) << curr->info.tipeJarak
             << setw(10) << curr->info.jarakMeter
             << setw(10) << curr->info.lintasan << "\n";
        curr = curr->next;
    }
    cout << "========================================================================\n";
}

NodeUma* createChild(InfoUma data) {
    NodeUma* C = new NodeUma;
    C->info = data;
    C->next = nullptr;
    return C;
}

void insertChild(NodeRace* parent, NodeUma* C) {
    if (parent == nullptr) {
        return;
    }
    if (parent->firstChild == nullptr) {
        parent->firstChild = C;
    } else {
        NodeUma* curr = parent->firstChild;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = C;
    }
}

NodeUma* findChild(NodeRace* parent, string idUma) {
    if (parent == nullptr) {
        return nullptr;
    }
    NodeUma* curr = parent->firstChild;
    string target = keHurufKecil(idUma);
    while (curr != nullptr) {
        if (keHurufKecil(curr->info.idUma) == target) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool deleteChild(NodeRace* parent, string idUma) {
    if (parent == nullptr || parent->firstChild == nullptr) {
        return false;
    }

    NodeUma* curr = parent->firstChild;
    NodeUma* prev = nullptr;
    string target = keHurufKecil(idUma);

    while (curr != nullptr && keHurufKecil(curr->info.idUma) != target) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        return false;
    }

    if (prev == nullptr) {
        parent->firstChild = curr->next;
    } else {
        prev->next = curr->next;
    }

    delete curr;
    return true;
}

void printChild(NodeRace* parent) {
    if (parent == nullptr) {
        cout << "Seri balapan tidak ditemukan.\n";
        return;
    }

    cout << "\nSeri: [" << parent->info.idRace << "] " << parent->info.namaRace
         << " (" << parent->info.tipeJarak << " " << parent->info.jarakMeter
         << "m, " << parent->info.lintasan << ")\n";

    if (parent->firstChild == nullptr) {
        cout << "  (Belum ada peserta Uma terdaftar di seri ini)\n";
        return;
    }

    cout << "  ------------------------------------------------------------------------------\n";
    cout << "  " << left << setw(7) << "ID"
         << setw(22) << "Nama Uma"
         << setw(18) << "Specialty"
         << setw(10) << "Base"
         << setw(11) << "Status"
         << setw(10) << "Efektif" << "\n";
    cout << "  ------------------------------------------------------------------------------\n";

    NodeUma* curr = parent->firstChild;
    cout << fixed << setprecision(1);
    while (curr != nullptr) {
        string spec = curr->info.spesialisasiJarak + "/" + curr->info.spesialisasiLintasan;
        string status = getStatusSpecialty(curr->info, parent->info);
        double efektif = hitungRatingEfektif(curr->info, parent->info);

        cout << "  " << left << setw(7) << curr->info.idUma
             << setw(22) << curr->info.namaUma
             << setw(18) << spec
             << setw(10) << curr->info.ratingDasar
             << setw(11) << status
             << setw(10) << efektif << "\n";
        curr = curr->next;
    }
    cout << "  ------------------------------------------------------------------------------\n";
}

void printAll(ListGrandPrix L) {
    if (L.first == nullptr) {
        cout << "Data Umamusume Grandprix masih kosong.\n";
        return;
    }

    cout << "\n==================== STRUKTUR UMAMUSUME GRANDPRIX ====================\n";
    NodeRace* curr = L.first;
    while (curr != nullptr) {
        printChild(curr);
        curr = curr->next;
    }
    cout << "======================================================================\n";
}

vector<NodeUma*> urutkanPesertaRace(NodeRace* race) {
    vector<NodeUma*> daftar;
    if (race == nullptr) {
        return daftar;
    }

    NodeUma* curr = race->firstChild;
    while (curr != nullptr) {
        daftar.push_back(curr);
        curr = curr->next;
    }

    size_t n = daftar.size();
    for (size_t i = 0; i + 1 < n; i++) {
        for (size_t j = 0; j + 1 < n - i; j++) {
            double r1 = hitungRatingEfektif(daftar[j]->info, race->info);
            double r2 = hitungRatingEfektif(daftar[j + 1]->info, race->info);
            if (r1 < r2) {
                NodeUma* temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
            }
        }
    }

    return daftar;
}

struct HasilLomba {
    NodeUma* uma;
    double efektif;
    int bonusAcak;
    double skorAkhir;
};

void simulasiPodium(NodeRace* race) {
    if (race == nullptr) {
        cout << "Seri balapan tidak ditemukan.\n";
        return;
    }

    if (race->firstChild == nullptr) {
        cout << "Belum ada peserta Uma di seri " << race->info.namaRace << ".\n";
        return;
    }

    vector<HasilLomba> hasil;
    NodeUma* curr = race->firstChild;
    while (curr != nullptr) {
        HasilLomba entri;
        entri.uma = curr;
        entri.efektif = hitungRatingEfektif(curr->info, race->info);
        entri.bonusAcak = rand() % 16;
        entri.skorAkhir = entri.efektif + entri.bonusAcak;
        hasil.push_back(entri);
        curr = curr->next;
    }

    size_t n = hasil.size();
    for (size_t i = 0; i + 1 < n; i++) {
        for (size_t j = 0; j + 1 < n - i; j++) {
            if (hasil[j].skorAkhir < hasil[j + 1].skorAkhir) {
                HasilLomba temp = hasil[j];
                hasil[j] = hasil[j + 1];
                hasil[j + 1] = temp;
            }
        }
    }

    cout << "\n======================== HASIL PODIUM GRAND PRIX ========================\n";
    cout << "Seri     : [" << race->info.idRace << "] " << race->info.namaRace << "\n";
    cout << "Trek     : " << race->info.tipeJarak << " " << race->info.jarakMeter
         << "m (" << race->info.lintasan << ")\n";
    cout << "-------------------------------------------------------------------------\n";
    cout << left << setw(6) << "Pos"
         << setw(21) << "Nama Uma"
         << setw(11) << "Status"
         << setw(10) << "Efektif"
         << setw(9) << "Acak"
         << setw(9) << "Skor"
         << setw(8) << "Poin" << "\n";
    cout << "-------------------------------------------------------------------------\n";

    cout << fixed << setprecision(1);
    for (size_t i = 0; i < hasil.size(); i++) {
        int poin = 0;
        if (i == 0) poin = 10;
        else if (i == 1) poin = 6;
        else if (i == 2) poin = 3;

        string status = getStatusSpecialty(hasil[i].uma->info, race->info);

        cout << left << setw(6) << (i + 1)
             << setw(21) << hasil[i].uma->info.namaUma
             << setw(11) << status
             << setw(10) << hasil[i].efektif
             << "+" << setw(8) << hasil[i].bonusAcak
             << setw(9) << hasil[i].skorAkhir
             << "+" << poin << "\n";
    }
    cout << "=========================================================================\n";
}
void cariJadwalUma(ListGrandPrix L, string kataKunci) {
    string target = keHurufKecil(kataKunci);
    bool ditemukan = false;

    cout << "\n=== HASIL PELACAKAN JADWAL UMA: \"" << kataKunci << "\" ===\n";
    cout << fixed << setprecision(1);

    NodeRace* currRace = L.first;
    while (currRace != nullptr) {
        NodeUma* currUma = currRace->firstChild;
        while (currUma != nullptr) {
            if (keHurufKecil(currUma->info.namaUma).find(target) != string::npos ||
                keHurufKecil(currUma->info.idUma) == target) {
                ditemukan = true;
                string status = getStatusSpecialty(currUma->info, currRace->info);
                double efektif = hitungRatingEfektif(currUma->info, currRace->info);

                cout << "- [" << currUma->info.idUma << "] " << currUma->info.namaUma
                     << " -> [" << currRace->info.idRace << "] " << currRace->info.namaRace
                     << " (" << currRace->info.tipeJarak << "/" << currRace->info.lintasan << ")"
                     << " | Status: " << status
                     << " | Efektif: " << efektif << "\n";
            }
            currUma = currUma->next;
        }
        currRace = currRace->next;
    }

    if (!ditemukan) {
        cout << "Tidak ada peserta Uma yang cocok dengan kata kunci tersebut.\n";
    }
}

void tampilkanKlasemenGrandPrix(ListGrandPrix L) {
    if (L.first == nullptr) {
        cout << "Belum ada seri balapan untuk dihitung klasemennya.\n";
        return;
    }

    vector<EntriKlasemen> klasemen;
    NodeRace* currRace = L.first;

    while (currRace != nullptr) {
        vector<NodeUma*> hasil = urutkanPesertaRace(currRace);
        for (size_t i = 0; i < hasil.size(); i++) {
            int poin = 0;
            int menang = 0;
            if (i == 0) {
                poin = 10;
                menang = 1;
            } else if (i == 1) {
                poin = 6;
            } else if (i == 2) {
                poin = 3;
            }

            int indeks = -1;
            for (size_t k = 0; k < klasemen.size(); k++) {
                if (keHurufKecil(klasemen[k].idUma) == keHurufKecil(hasil[i]->info.idUma)) {
                    indeks = static_cast<int>(k);
                    break;
                }
            }

            if (indeks == -1) {
                EntriKlasemen baru;
                baru.idUma = hasil[i]->info.idUma;
                baru.namaUma = hasil[i]->info.namaUma;
                baru.totalPoin = poin;
                baru.jumlahSeri = 1;
                baru.jumlahMenang = menang;
                klasemen.push_back(baru);
            } else {
                klasemen[indeks].totalPoin += poin;
                klasemen[indeks].jumlahSeri += 1;
                klasemen[indeks].jumlahMenang += menang;
            }
        }
        currRace = currRace->next;
    }

    if (klasemen.empty()) {
        cout << "Belum ada peserta Uma di seluruh seri.\n";
        return;
    }

    size_t n = klasemen.size();
    for (size_t i = 0; i + 1 < n; i++) {
        for (size_t j = 0; j + 1 < n - i; j++) {
            bool perluTukar = false;
            if (klasemen[j].totalPoin < klasemen[j + 1].totalPoin) {
                perluTukar = true;
            } else if (klasemen[j].totalPoin == klasemen[j + 1].totalPoin) {
                if (klasemen[j].jumlahMenang < klasemen[j + 1].jumlahMenang) {
                    perluTukar = true;
                } else if (klasemen[j].jumlahMenang == klasemen[j + 1].jumlahMenang &&
                           klasemen[j].namaUma > klasemen[j + 1].namaUma) {
                    perluTukar = true;
                }
            }

            if (perluTukar) {
                EntriKlasemen temp = klasemen[j];
                klasemen[j] = klasemen[j + 1];
                klasemen[j + 1] = temp;
            }
        }
    }

    cout << "\n================= KLASEMEN UMUM UMAMUSUME GRANDPRIX =================\n";
    cout << left << setw(6) << "Rank"
         << setw(7) << "ID"
         << setw(22) << "Nama Uma"
         << setw(10) << "Seri"
         << setw(10) << "Juara 1"
         << setw(10) << "Total Poin" << "\n";
    cout << "---------------------------------------------------------------------\n";

    for (size_t i = 0; i < klasemen.size(); i++) {
        cout << left << setw(6) << (i + 1)
             << setw(7) << klasemen[i].idUma
             << setw(22) << klasemen[i].namaUma
             << setw(10) << klasemen[i].jumlahSeri
             << setw(10) << klasemen[i].jumlahMenang
             << setw(10) << klasemen[i].totalPoin << "\n";
    }
    cout << "---------------------------------------------------------------------\n";
    cout << "Juara Umum Sementara: " << klasemen[0].namaUma
         << " (" << klasemen[0].totalPoin << " poin)\n";
    cout << "=====================================================================\n";
}

void muatDataAwal(ListGrandPrix &L) {
    NodeRace* gp1 = createParent({"GP01", "Sprinters Stakes", "Sprint", 1200, "Turf"});
    NodeRace* gp2 = createParent({"GP02", "February Stakes", "Mile", 1600, "Dirt"});
    NodeRace* gp3 = createParent({"GP03", "Tokyo Yushun", "Medium", 2400, "Turf"});
    NodeRace* gp4 = createParent({"GP04", "Arima Kinen", "Long", 2500, "Turf"});

    insertParent(L, gp1);
    insertParent(L, gp2);
    insertParent(L, gp3);
    insertParent(L, gp4);

    insertChild(gp1, createChild({"U01", "Sakura Bakushin O", "Sprint", "Turf", 85.0}));
    insertChild(gp1, createChild({"U02", "Curren Chan", "Sprint", "Turf", 74.0}));
    insertChild(gp1, createChild({"U03", "Taiki Shuttle", "Mile", "Turf", 76.0}));
    insertChild(gp1, createChild({"U04", "King Halo", "Sprint", "Turf", 62.0}));

    insertChild(gp2, createChild({"U05", "Smart Falcon", "Mile", "Dirt", 84.0}));
    insertChild(gp2, createChild({"U06", "Agnes Digital", "Mile", "Dirt", 73.0}));
    insertChild(gp2, createChild({"U03", "Taiki Shuttle", "Mile", "Turf", 76.0}));
    insertChild(gp2, createChild({"U07", "Haru Urara", "Sprint", "Dirt", 52.0}));

    insertChild(gp3, createChild({"U08", "Symboli Rudolf", "Medium", "Turf", 88.0}));
    insertChild(gp3, createChild({"U09", "Tokai Teio", "Medium", "Turf", 77.0}));
    insertChild(gp3, createChild({"U10", "Gold Ship", "Long", "Turf", 83.0}));
    insertChild(gp3, createChild({"U11", "Nice Nature", "Medium", "Turf", 58.0}));

    insertChild(gp4, createChild({"U10", "Gold Ship", "Long", "Turf", 83.0}));
    insertChild(gp4, createChild({"U12", "Mejiro McQueen", "Long", "Turf", 80.0}));
    insertChild(gp4, createChild({"U13", "Rice Shower", "Long", "Turf", 64.0}));
    insertChild(gp4, createChild({"U05", "Smart Falcon", "Mile", "Dirt", 84.0}));
}

void bersihkanMemori(ListGrandPrix &L) {
    while (L.first != nullptr) {
        deleteParent(L, L.first->info.idRace);
    }
}
