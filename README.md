## UmaGP (Umamusume Grandprix)

Program C++ berbasis Multi Linked List (MLL) untuk Tugas Besar mata kuliah Struktur Data. Studi kasusnya adalah manajemen seri balapan dan peserta Uma.

### Struktur Data
- **Parent (`NodeRace`)**: daftar seri balapan (`idRace`, `namaRace`, `tipeJarak`, `jarakMeter`, `lintasan`).
- **Child (`NodeUma`)**: daftar peserta Uma di tiap seri (`idUma`, `namaUma`, `spesialisasiJarak`, `spesialisasiLintasan`, `ratingDasar`).

Saat dijalankan, program otomatis memuat 4 seri balapan awal (`GP01`–`GP04`) dan 16 data peserta.

### Fitur
- Operasi dasar Parent: `create`, `insert`, `find`, `delete` (menghapus child terlebih dahulu agar tidak terjadi memory leak), dan `print`.
- Operasi dasar Child: `create`, `insert`, `find`, `delete`, dan `print`.
- `printAll`: menampilkan seluruh seri balapan beserta daftar pesertanya.
- **Rating Efektif**: mencocokkan specialty jarak dan lintasan Uma dengan trek seri (`OPTIMAL` x1.00, `ADAPTIF` x0.85, `MISMATCH` x0.70).
- **Simulasi Podium**: mengurutkan peringkat peserta pada satu seri berdasarkan Rating Efektif ditambah nilai acak 0–15.
- **Lacak Jadwal Uma**: mencari seri apa saja yang diikuti satu Uma lintas Parent.
- **Klasemen Umum**: mengakumulasi poin dari seluruh seri (Juara 1 = 10, Juara 2 = 6, Juara 3 = 3) untuk menentukan peringkat sementara.

### Cara Menjalankan
**Menggunakan Code::Blocks:**
Buka file `Umaprix/Umaprix.cbp`, lalu tekan `F9` (Build and Run).

**Menggunakan Terminal (g++):**
```bash
cd Umaprix
g++ -std=c++11 main.cpp Uma.cpp -o Umaprix
./Umaprix
```

## Anggota
- Naufal Indra Waskhita       (103022500110)
- Muhammad Khoirul Izzan J.F. (103022500084)
