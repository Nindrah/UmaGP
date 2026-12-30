#include "Uma.h"
#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>

int inputAngkaBulat(string prompt) {
    int nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input harus berupa angka. Coba lagi.\n";
    }
}

double inputRating(string prompt) {
    double nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai && nilai >= 50.0 && nilai <= 100.0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Rating harus berupa angka antara 50 sampai 100.\n";
    }
}

string inputTeks(string prompt) {
    string teks;
    while (true) {
        cout << prompt;
        getline(cin, teks);
        if (!teks.empty()) {
            return teks;
        }
        cout << "Input tidak boleh kosong. Coba lagi.\n";
    }
}

string pilihJarak() {
    while (true) {
        cout << "Pilih Tipe Jarak (1. Sprint | 2. Mile | 3. Medium | 4. Long): ";
        int p = inputAngkaBulat("");
        switch (p) {
            case 1: return "Sprint";
            case 2: return "Mile";
            case 3: return "Medium";
            case 4: return "Long";
            default: cout << "Pilihan tidak valid.\n";
        }
    }
}

string pilihLintasan() {
    while (true) {
        cout << "Pilih Lintasan (1. Turf | 2. Dirt): ";
        int p = inputAngkaBulat("");
        switch (p) {
            case 1: return "Turf";
            case 2: return "Dirt";
            default: cout << "Pilihan tidak valid.\n";
        }
    }
}

void tampilkanMenu() {
    cout << "\n================ UMAMUSUME GRANDPRIX ================\n";
    cout << "[DATA & FITUR GRAND PRIX]\n";
    cout << " 1. Tampilkan Semua Seri & Peserta (Print All)\n";
    cout << " 2. Simulasi Podium per Seri Balapan\n";
    cout << " 3. Lacak Jadwal & Performa Uma (Cari Lintas Seri)\n";
    cout << " 4. Klasemen Umum Umamusume Grandprix\n";
    cout << "\n[KELOLA PESERTA UMA - OPERASI CHILD]\n";
    cout << " 5. Tambah Peserta Uma ke Seri (Insert Child)\n";
    cout << " 6. Hapus Peserta Uma dari Seri (Delete Child)\n";
    cout << " 7. Cari Peserta Uma di Seri Tertentu (Find Child)\n";
    cout << " 8. Tampilkan Peserta di Seri Tertentu (Print Child)\n";
    cout << "\n[KELOLA SERI BALAPAN - OPERASI PARENT]\n";
    cout << " 9. Tampilkan Daftar Seri Balapan (Print Parent)\n";
    cout << "10. Cari Seri Balapan (Find Parent)\n";
    cout << "11. Tambah Seri Balapan Baru (Insert Parent)\n";
    cout << "12. Hapus Seri Balapan (Delete Parent)\n";
    cout << " 0. Keluar\n";
    cout << "=====================================================\n";
}

int main() {
    srand(time(0));
    ListGrandPrix gp;
    createList(gp);
    muatDataAwal(gp);

    int pilihan = -1;
    while (pilihan != 0) {
        tampilkanMenu();
        pilihan = inputAngkaBulat("Pilih menu (0-12): ");

        switch (pilihan) {
            case 1: {
                printAll(gp);
                break;
            }
            case 2: {
                printParent(gp);
                string idRace = inputTeks("Masukkan ID Seri untuk simulasi podium: ");
                NodeRace* race = findParent(gp, idRace);
                simulasiPodium(race);
                break;
            }
            case 3: {
                string kunci = inputTeks("Masukkan nama atau ID Uma yang ingin dilacak: ");
                cariJadwalUma(gp, kunci);
                break;
            }
            case 4: {
                tampilkanKlasemenGrandPrix(gp);
                break;
            }
            case 5: {
                printParent(gp);
                string idRace = inputTeks("Masukkan ID Seri tujuan: ");
                NodeRace* race = findParent(gp, idRace);
                if (race == nullptr) {
                    cout << "Seri balapan tidak ditemukan.\n";
                    break;
                }

                InfoUma data;
                data.idUma = inputTeks("ID Uma (contoh U14): ");
                if (findChild(race, data.idUma) != nullptr) {
                    cout << "Uma dengan ID tersebut sudah terdaftar di seri ini.\n";
                    break;
                }
                data.namaUma = inputTeks("Nama Uma: ");
                cout << "Specialty Jarak:\n";
                data.spesialisasiJarak = pilihJarak();
                cout << "Specialty Lintasan:\n";
                data.spesialisasiLintasan = pilihLintasan();
                data.ratingDasar = inputRating("Rating Dasar (50-100): ");

                insertChild(race, createChild(data));
                cout << "Peserta Uma berhasil ditambahkan ke " << race->info.namaRace << ".\n";
                break;
            }
            case 6: {
                printParent(gp);
                string idRace = inputTeks("Masukkan ID Seri: ");
                NodeRace* race = findParent(gp, idRace);
                if (race == nullptr) {
                    cout << "Seri balapan tidak ditemukan.\n";
                    break;
                }
                printChild(race);
                string idUma = inputTeks("Masukkan ID Uma yang akan dihapus: ");
                if (deleteChild(race, idUma)) {
                    cout << "Peserta Uma berhasil dihapus dari seri.\n";
                } else {
                    cout << "ID Uma tidak ditemukan di seri ini.\n";
                }
                break;
            }
            case 7: {
                printParent(gp);
                string idRace = inputTeks("Masukkan ID Seri: ");
                NodeRace* race = findParent(gp, idRace);
                if (race == nullptr) {
                    cout << "Seri balapan tidak ditemukan.\n";
                    break;
                }
                string idUma = inputTeks("Masukkan ID Uma yang dicari: ");
                NodeUma* uma = findChild(race, idUma);
                if (uma != nullptr) {
                    cout << "Ditemukan: [" << uma->info.idUma << "] " << uma->info.namaUma
                         << " (" << uma->info.spesialisasiJarak << "/" << uma->info.spesialisasiLintasan
                         << ") | Base: " << uma->info.ratingDasar
                         << " | Status: " << getStatusSpecialty(uma->info, race->info)
                         << " | Efektif: " << hitungRatingEfektif(uma->info, race->info) << "\n";
                } else {
                    cout << "Peserta Uma tidak ditemukan di seri ini.\n";
                }
                break;
            }
            case 8: {
                printParent(gp);
                string idRace = inputTeks("Masukkan ID Seri: ");
                NodeRace* race = findParent(gp, idRace);
                printChild(race);
                break;
            }
            case 9: {
                printParent(gp);
                break;
            }
            case 10: {
                string idRace = inputTeks("Masukkan ID Seri yang dicari: ");
                NodeRace* race = findParent(gp, idRace);
                if (race != nullptr) {
                    cout << "Ditemukan: [" << race->info.idRace << "] " << race->info.namaRace
                         << " (" << race->info.tipeJarak << " " << race->info.jarakMeter
                         << "m, " << race->info.lintasan << ")\n";
                } else {
                    cout << "Seri balapan tidak ditemukan.\n";
                }
                break;
            }
            case 11: {
                InfoRace data;
                data.idRace = inputTeks("ID Seri Baru (contoh GP05): ");
                if (findParent(gp, data.idRace) != nullptr) {
                    cout << "ID Seri sudah digunakan.\n";
                    break;
                }
                data.namaRace = inputTeks("Nama Seri Balapan: ");
                data.tipeJarak = pilihJarak();
                do {
                    data.jarakMeter = inputAngkaBulat("Jarak dalam meter (contoh 2000): ");
                    if (data.jarakMeter <= 0) {
                        cout << "Jarak harus lebih dari 0 meter.\n";
                    }
                } while (data.jarakMeter <= 0);
                data.lintasan = pilihLintasan();

                insertParent(gp, createParent(data));
                cout << "Seri balapan baru berhasil ditambahkan.\n";
                break;
            }
            case 12: {
                printParent(gp);
                string idRace = inputTeks("Masukkan ID Seri yang akan dihapus: ");
                if (deleteParent(gp, idRace)) {
                    cout << "Seri balapan beserta seluruh pesertanya berhasil dihapus.\n";
                } else {
                    cout << "Seri balapan tidak ditemukan.\n";
                }
                break;
            }
            case 0: {
                bersihkanMemori(gp);
                cout << "Memori dibersihkan. Program selesai.\n";
                break;
            }
            default: {
                cout << "Pilihan menu tidak tersedia.\n";
                break;
            }
        }
    }

    return 0;
}
