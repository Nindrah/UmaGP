# UmaGP (Umamusume Grandprix)

Program C++ berbasis Multi Linked List (MLL) untuk Tugas Besar mata kuliah Struktur Data. Studi kasusnya adalah manajemen seri balapan (*Parent*) dan peserta Uma (*Child*).

## Struktur Data
- **Parent (`NodeRace`)**: daftar seri balapan (`idRace`, `namaRace`, `tipeJarak`, `jarakMeter`, `lintasan`).
- **Child (`NodeUma`)**: daftar peserta Uma di tiap seri (`idUma`, `namaUma`, `spesialisasiJarak`, `spesialisasiLintasan`, `ratingDasar`).

Saat dijalankan, program otomatis memuat 4 seri balapan awal (`GP01`–`GP04`) dan 16 data peserta.

## Fitur
- **Operasi dasar Parent**: `create`, `insert`, `find`, `delete` (menghapus seluruh child terlebih dahulu agar bebas *memory leak*), dan `print`.
- **Operasi dasar Child**: `create`, `insert`, `find`, `delete`, dan `print`.
- **`printAll`**: menampilkan seluruh seri balapan beserta daftar pesertanya.
- **Rating Efektif**: mencocokkan specialty jarak dan lintasan Uma dengan trek seri (`OPTIMAL` ×1.00, `ADAPTIF` ×0.85, `MISMATCH` ×0.70).
- **Simulasi Podium**: mensimulasikan hasil satu seri balapan berdasarkan Rating Efektif ditambah faktor acak `0–15`.
- **Lacak Jadwal Uma**: mencari seri apa saja yang diikuti satu Uma lintas Parent berdasarkan nama atau ID.
- **Klasemen Umum**: mengakumulasi poin dari seluruh seri berdasarkan peringkat Rating Efektif murni (Juara 1 = 10, Juara 2 = 6, Juara 3 = 3) untuk menentukan juara umum sementara.

## Cara Menjalankan
**Menggunakan Code::Blocks:**
Buka file `Uma/Umaprix.cbp`, lalu tekan `F9` (Build and Run).

**Menggunakan Terminal (`g++`):**
```bash
cd Uma
g++ -std=c++11 main.cpp Uma.cpp -o Umaprix
./Umaprix
```

## Anggota
- Naufal Indra Waskhita (103022500110)
- Muhammad Khoirul Izzan J.F. (103022500084)
