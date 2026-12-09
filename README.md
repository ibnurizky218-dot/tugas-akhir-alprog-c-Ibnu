# Sistem Rekap & Evaluasi Kebiasaan Tidur (Sleep Debt Tracker)

- **Nama Lengkap :** Muhammad Ibnu Rizky
- **Kelas:** MKB 1A
- **Mata Kuliah:** algoritma dan pemrograman

## Ringkasan Masalah, Pengguna, Solusi, dan Batasan

- **Masalah:** Mahasiswa yang sering begadang untuk mengerjakan tugasnya yang membuatkan jam tidurnya terganggu dan bahaya untuk kesehatan
- **Calon Pengguna:** Mahasiswa (khususnya mahasiswa perantau/anak kos dengan jadwal kuliah pagi dan beban tugas padat).
- **Solusi:** Program terminal C yang mencatat rekap & analisis, menghitung rata rata jam tidur, total utang tidur, menghitung skor kualitas tidur, mengurutkan berdasarkan skor dari terburuk ke terbaik  atau terbaik ke terburuk, dan mencari catatan berdasarkan tanggalnya.
- **Batasan Program:**
  1. Kapasitas penyimpanan maksimal **31 catatan harian** per sesi program berjalan.
  2. Standar kebutuhan tidur ideal ditetapkan secara tetap sebesar **8,0 jam per hari**.
  3. Data disimpan sementara di memori utama (RAM) menggunakan *Array of Struct* selama program berjalan tanpa basis data eksternal maupun penyimpanan file permanen.
  4. Program bersifat pemantauan mandiri dan bukan merupakan alat diagnosis medis.
  5. Pencarian tanggal menggunakan pencocokan teks eksak sesuai format `DD-MM-YYYY`.
  6. Program berjalan pada antarmuka berbasis teks (CLI) dan belum memiliki *Graphical User Interface* (GUI).

---

## Daftar Fitur dan Pemetaan Konsep Pemrograman
| No | Fitur Utama | Konsep Algoritma & Pemrograman | Nama Fungsi & Lokasi Berkas |
|:---|:---|:---|:---|
| 1 | **Struktur Data Catatan Tidur** | `typedef struct` (`CatatanTidur`) dan *Array of Struct* (`CatatanTidur daftar[31]`) | Deklarasi global & `main()` di `src/main.c` |
| 2 | **Menu Utama Interaktif** | Perulangan `do-while`, percabangan `switch-case`, dan pembersihan *buffer* `stdin` | Fungsi `main()` di `src/main.c` |
| 3 | **Perhitungan Evaluasi Otomatis** | Operasi aritmatika, operator ternary (`? :`), percabangan `if-else if-else`, dan `strcpy()` | Fungsi `hitungEvaluasi()` di `src/main.c` |
| 4 | **Tambah Catatan & Validasi Input** | Fungsi modular dengan pointer (`int *jumlah`) dan validasi rentang nilai (`do-while`) | Fungsi `tambahData()` di `src/main.c` |
| 5 | **Tampilkan Rekap & Statistik** | Penelusuran array (*array traversal*) menggunakan perulangan `for` serta akumulasi rata-rata dan total utang | Fungsi `tampilkanRekap()` di `src/main.c` |
| 6 | **Urutkan Kualitas Tidur (2 Arah)** | Algoritma pengurutan **Selection Sort** secara menaik (*Terburuk -> Terbaik*) dan menurun (*Terbaik -> Terburuk*) | Fungsi `urutkanData()` di `src/main.c` |
| 7 | **Cari Catatan berdasarkan Tanggal** | Algoritma pencarian **Linear Search** menggunakan perbandingan string `strcmp()` | Fungsi `cariData()` di `src/main.c` |
| 8 | **Muat 5 Data Contoh (Simulasi)** | Inisialisasi *Array of Struct* dan pemanggilan fungsi evaluasi dalam perulangan `for` | Fungsi `muatContoh()` di `src/main.c` |

---

##  Lingkungan Pengujian, Kompilasi, dan Cara Menjalankan
### Lingkungan Pengujian
- **Bahasa Pemrograman:** C
- **Compiler:** GCC (*GNU Compiler Collection* / MinGW)
- **Kode Editor & Terminal:** Visual Studio Code / PowerShell / CMD (Windows)

### Perintah Kompilasi dan Eksekusi
Buka terminal pada direktori utama repositori, lalu jalankan perintah berikut:
- **Windows (CMD / PowerShell):**
  ```bash
  gcc -Wall -Wextra src/main.c -o sleep_tracker.exe
  .\sleep_tracker.exe

## Contoh Penggunaan Program 

```
=== SLEEP DEBT TRACKER (0/31) ===
1. Tambah Catatan Tidur
2. Tampilkan Rekap & Analisis
3. Urutkan (Skor Terburuk -> Terbaik)
4. Urutkan (Skor Terbaik -> Terburuk)
5. Cari berdasarkan Tanggal
6. Muat 5 Data Contoh
0. Keluar
Pilih menu: 6

[SUKSES] 5 data contoh dimuat!

=== SLEEP DEBT TRACKER (5/31) ===
1. Tambah Catatan Tidur
2. Tampilkan Rekap & Analisis
3. Urutkan (Skor Terburuk -> Terbaik)
4. Urutkan (Skor Terbaik -> Terburuk)
5. Cari berdasarkan Tanggal
6. Muat 5 Data Contoh
0. Keluar
Pilih menu: 3

[SUKSES] Data diurutkan dari Skor Terburuk ke Terbaik:

====================================================================
No   | Tanggal     | Durasi  | Utang   | Skor   | Status
--------------------------------------------------------------------
1    | 04-12-2026  |  3.5 j  |  4.5 j  |  34.3  | Kelelahan Kritis
2    | 02-12-2026  |  4.5 j  |  3.5 j  |  49.8  | Kelelahan Kritis
3    | 05-12-2026  |  6.0 j  |  2.0 j  |  69.0  | Kurang Tidur
4    | 01-12-2026  |  7.5 j  |  0.5 j  |  88.3  | Optimal
5    | 03-12-2026  |  8.0 j  |  0.0 j  | 100.0  | Optimal
====================================================================
Rata-rata Tidur: 5.90 jam | Total Utang Tidur: 10.50 jam
```
## Tautan Berkas Repositori

- [Usulan Masalah](docs/usulan-masalah.md)
- [Rancangan program](docs/rancangan.md)
- [Laporan AKhir](docs/laporan.md)
- [Laporan Pengujian](docs/pengujian.md)
- [Catatan Proses (3 Entri)](docs/catatan-proses.md)
- [pernyataan penggunaan AI dan sumber lain](docs/penggunaan-ai.md)

## Link Vidio Presentasi

- Link Video (Maks. 3 Menit):https://youtu.be/zBjLFBjepfg?si=hW06ySNVEILGveSP

## Sumber Pustaka dan Referensi Kode yang Digunakan
1. Pustaka Standar Bahasa C:
    - `<stdio.h>` Digunakan untuk operasi input dan output standar pada terminal (`printf`, `scanf`, `getchar`).
    - `<string.h>` — Digunakan untuk menyalin string kategori status (`strcpy`) dan membandingkan teks tanggal pada fitur pencarian (`strcmp`).
2. Sumber Belajar & Referensi Algoritma Mandiri:
    - **Materi Kuliah Algoritma dan Pemrograman & Dokumentasi Referensi C** 
    - **W3Schools:** Digunakan sebagai acuan sintaks `typedef struct`, array of struct, pointer parameter fungsi, algoritma Selection Sort, serta Linear Search.
3. Asisten Diskusi & Code Review:
    - Google Gemini: Digunakan untuk diskusi penyederhanaan struktur `struct`, pengecekan input buffer pada `scanf`, serta peninjauan tata letak dokumentasi (rincian lengkap tercatat pada [penggunaan AI](docs/penggunaan-ai.md)).
