# Usulan Masalah: Sistem Rekap & Evaluasi Kebiasaan Tidur (Sleep Debt Tracker)

## 1. Latar Belakang & Konteks Pengguna

- **Pengguna Utama:** Mahasiswa (khususnya mahasiswa perantau/anak kos dengan jadwal kuliah pagi dan beban tugas padat).
- **Konteks Operasional:** Pemantauan pola istirahat dan evaluasi utang tidur harian mahasiswa secara mandiri di lingkungan kos atau asrama.

## 2. Rumusan Masalah

Mahasiswa sering begadang untuk menyelesaikan tugas kuliah sehingga durasi tidur menjadi tidak menentu. Selama ini, mahasiswa hanya mengandalkan perasaan subjektif ("merasa lelah") tanpa mencatat dan menghitung berapa jam akumulasi utang tidur (*sleep debt*) yang menumpuk, sehingga kesulitan mengidentifikasi hari mana yang kualitas tidurnya paling buruk.

## 3. Bukti Tahap *Empathize*

Berdasarkan hasil obrolan singkat dengan salah satu mahasiswa, Karena sering begadang mengerjakan tugas kuliah hingga larut malam, jam tidur jadi berantakan dan sering merasa lelah atau sulit berkonsentrasi saat kelas pagi. Selama ini tidak pernah ada catatan berapa jam kekurangan tidur yang menumpuk dari hari ke hari, sehingga sulit mengetahui seberapa parah pola tidur dalam seminggu terakhir.

## 4. Solusi yang Diusulkan

Membangun **aplikasi berbasis terminal (CLI)** menggunakan bahasa pemrograman **C** yang ringan, cepat, dan mudah dioperasikan melalui keyboard. Aplikasi ini berfungsi untuk mencatat durasi dan tingkat kesegaran tidur harian, menghitung **utang tidur** (selisih dari target ideal 8 jam), menghitung **skor kualitas tidur (0–100)**, mengklasifikasikan status kelelahan (`Optimal`, `Kurang Tidur`, `Kelelahan Kritis`), mengurutkan catatan berdasarkan skor kualitas, serta mencari riwayat tidur berdasarkan tanggal secara instan.

## 5. Batasan Sistem

- Sistem **hanya** melakukan operasi pencatatan dan perhitungan evaluasi mandiri berdasarkan input pengguna (bukan alat diagnosis medis dan tidak terhubung dengan sensor/smartwatch).
- Standar kebutuhan tidur ideal ditetapkan secara tetap sebesar **8,0 jam per hari**.
- Penyimpanan data bersifat sementara di memori utama (*in-memory* menggunakan *Array of Struct* dengan kapasitas maksimal 31 hari) selama program berjalan, **tanpa menggunakan database** eksternal maupun koneksi jaringan.

## 6. Rencana Struktur Data & Algoritma

### A. Rencana Atribut `Struct` (`CatatanTidur`)

| Nama Atribut   | Tipe Data  | Keterangan                                                                 |
| :------------- | :--------- | :------------------------------------------------------------------------- |
| `tanggal`      | `char[15]` | Tanggal catatan tidur (format: `DD-MM-YYYY`)                               |
| `durasiJam`    | `float`    | Total lama tidur dalam satuan jam (contoh: `7.5`)                          |
| `skalaSegar`   | `int`      | Penilaian subjektif tingkat kesegaran saat bangun (skala 1 - 5)            |
| `utangTidur`   | `float`    | Hasil hitung selisih dari target 8 jam (`0.0` jika durasi >= 8.0 jam)      |
| `skorKualitas` | `float`    | Hasil hitung indeks kualitas tidur (skala 0 - 100)                         |
| `status`       | `char[20]` | Penanda status otomatis (`Optimal`, `Kurang Tidur`, atau `Kelelahan Kritis`) |

### B. Rencana `Sorting` (Selection Sort)

1. **Berdasarkan `skorKualitas` (Ascending / Terburuk ke Terbaik):** Membantu pengguna mengetahui hari-hari mana saja yang memiliki kualitas tidur paling buruk agar segera dievaluasi.
2. **Berdasarkan `skorKualitas` (Descending / Terbaik ke Terburuk):** Menampilkan pencapaian hari dengan kualitas tidur paling optimal sebagai acuan pola istirahat yang baik.

### C. Rencana `Searching` (Linear Search)

1. **Pencarian Berdasarkan `tanggal`:** Memungkinkan pengguna mengecek detail durasi, utang tidur, skor kualitas, dan status pada tanggal tertentu secara cepat.
