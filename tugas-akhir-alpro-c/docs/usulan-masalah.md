# Usulan Masalah: Sistem Rekap & Evaluasi Kebiasaan Tidur (Sleep Debt Tracker)

## 1. Latar Belakang & Konteks Pengguna

- **Pengguna Utama:** Mahasiswa (khususnya mahasiswa perantau/anak kos dengan jadwal kuliah pagi dan beban tugas padat).
- **Konteks Operasional:** Pemantauan pola istirahat harian mahasiswa secara mandiri di lingkungan kos/asrama[cite: 1].

## 2. Rumusan Masalah & Cara Penanganan Saat Ini

Mahasiswa sering begadang untuk menyelesaikan tugas kuliah sehingga durasi tidur menjadi tidak menentu. Selama ini, mahasiswa hanya mengandalkan perasaan subjektif ("merasa lelah") tanpa mencatat atau menghitung berapa jam akumulasi utang tidur (*sleep debt*) yang menumpuk selama beberapa hari, sehingga kesulitan mengevaluasi hari mana yang kualitas tidurnya paling buruk[cite: 1].

## 3. Bukti Tahap *Empathize*

Berdasarkan hasil obrolan singkat dengan [Inisial Teman, misal: A.R.], mahasiswa semester 1 yang tinggal di kos, ia sering mengalami kelelahan dan sulit berkonsentrasi saat kelas pagi karena tidur di atas pukul 01.00 WIB selama beberapa hari berturut-turut, namun tidak pernah merekap total jam tidur yang hilang maupun mengevaluasi tingkat kelelahannya secara terukur[cite: 1].

## 4. Solusi yang Diusulkan

Membangun **aplikasi berbasis terminal (CLI)** menggunakan bahasa pemrograman **C** yang ringan dan mudah dioperasikan melalui keyboard. Aplikasi ini berfungsi untuk mencatat riwayat tidur harian, menghitung **utang tidur harian** (selisih dari standar ideal 8 jam), menghitung **skor kualitas tidur (0–100)**, mengklasifikasikan status kelelahan (`Optimal`, `Kurang Tidur`, `Kelelahan Kritis`), mengurutkan catatan berdasarkan skor kualitas, serta mencari riwayat tidur berdasarkan tanggal atau status secara instan[cite: 1, 2].

## 5. Batasan Sistem

- Sistem hanya melakukan pencatatan dan perhitungan evaluasi mandiri berdasarkan input pengguna (bukan alat diagnosis medis dan tidak terhubung dengan sensor/smartwatch)[cite: 1, 2].
- Standar kebutuhan tidur ideal ditetapkan secara tetap sebesar **8,0 jam per hari**.
- Penyimpanan data bersifat sementara di memori utama (*in-memory* menggunakan *Array of Struct* dengan kapasitas maksimal 31 hari) selama program berjalan, **tanpa menggunakan database** eksternal maupun koneksi internet[cite: 2].

## 6. Rencana Struktur Data & Algoritma

### A. Rencana Atribut `Struct` (`CatatanTidur`)

| Nama Atribut         | Tipe Data  | Keterangan                                                        |
| :------------------- | :--------- | :---------------------------------------------------------------- |
| `idHari`             | `int`      | Nomor urut pencatatan hari (1 - 31)                               |
| `tanggal`            | `char[15]` | Tanggal catatan tidur (format: `DD-MM-YYYY`)                      |
| `jamMulaiTidur`      | `int`      | Jam mulai tidur dalam format 24 jam (0 - 23)                      |
| `durasiJam`          | `float`    | Total lama tidur dalam satuan jam (contoh: `7.5`)                |
| `frekuensiTerbangun` | `int`      | Jumlah terbangun di tengah malam (kali)                           |
| `skalaSegar`         | `int`      | Penilaian subjektif tingkat kesegaran saat bangun (skala 1 - 5)   |
| `utangTidur`         | `float`    | Hasil hitung selisih dari target 8 jam (`0` jika durasi >= 8 jam) |
| `skorKualitas`       | `float`    | Hasil hitung indeks kualitas tidur (skala 0 - 100)                |
| `status`             | `char[25]` | Klasifikasi otomatis (`Optimal`, `Kurang Tidur`, `Kelelahan Kritis`) |

### B. Rencana `Sorting` (Selection Sort)

1. **Berdasarkan `skorKualitas` (Ascending):** Mengurutkan catatan dari skor terendah ke tertinggi (terburuk ke terbaik) untuk mengidentifikasi hari-hari dengan kualitas tidur paling buruk[cite: 2].
2. **Berdasarkan `skorKualitas` (Descending):** Mengurutkan catatan dari skor tertinggi ke terendah (terbaik ke terburuk) untuk melihat pencapaian pola tidur terbaik[cite: 2].

### C. Rencana `Searching` (Linear Search)

1. **Pencarian Berdasarkan `tanggal`:** Memungkinkan pengguna mengecek detail durasi, utang tidur, dan skor kualitas pada tanggal tertentu[cite: 2].
2. **Pencarian Berdasarkan `status`:** Memudahkan pengguna memfilter seluruh hari yang masuk kategori tertentu (misalnya mencari semua hari dengan status `Kritis` atau `Optimal`)[cite: 2].