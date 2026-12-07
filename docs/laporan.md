# Laporan Tugas Akhir :Sistem Rekap & Evaluasi Kebiasaan Tidur (Sleep Debt Tracker)

- **Nama Lengkap :** Muhammad Ibnu Rizky
- **Kelas:** MKB 1A
- **Mata Kuliah:** algoritma dan pemrograman

---

## 1. Analisis Masalah dan Bukti *Empathize*

### Konteks, Pengguna, dan Masalah
Masalah ini dialami oleh mahasiswa (khususnya mahasiswa perantau/anak kos) yang memiliki jadwal perkuliahan pagi serta beban tugas harian yang padat. Kebiasaan begadang untuk menyelesaikan tugas kuliah membuat durasi dan kualitas tidur menjadi tidak menentu. Karena selama ini mahasiswa hanya mengandalkan perasaan subjektif ("merasa lelah") tanpa pernah mencatat dan menghitung berapa jam akumulasi utang tidur (*sleep debt*) yang menumpuk selama beberapa hari, pengguna kesulitan mengevaluasi pola istirahat maupun mengenali hari mana yang kualitas tidurnya paling buruk.

### Bukti Tahap *Empathize*
**Catatan Hasil Obrolan Singkat (Anonim – Mahasiswa):**
> Karena sering begadang mengerjakan tugas kuliah hingga larut malam, jam tidur jadi berantakan dan sering merasa lelah atau sulit berkonsentrasi saat kelas pagi. Selama ini tidak pernah ada catatan berapa jam kekurangan tidur yang menumpuk dari hari ke hari, sehingga sulit mengetahui seberapa parah pola tidur dalam seminggu terakhir.

---

## 2. Solusi dan Batasan Program

### Solusi dan Manfaat
Program berbasis terminal (CLI) berbahasa C ini membantu mahasiswa mencatat dan mengevaluasi kebiasaan tidur harian melalui fitur:
- **Pencatatan terstruktur** (`tanggal`, `durasiJam`, `skalaSegar`) beserta opsi **muat 5 data contoh** untuk simulasi cepat.
- **Pengolahan data evaluasi otomatis:** menghitung utang tidur harian (selisih dari standar ideal `8.0` jam), indeks kualitas tidur (`0–100`), dan klasifikasi status (`Optimal`, `Kurang Tidur`, atau `Kelelahan Kritis`).
- **Rekap tabel & statistik:** menampilkan seluruh catatan beserta rata-rata durasi tidur dan total akumulasi utang tidur.
- **Pengurutan kualitas tidur (*sorting*)** dua arah: dari skor terburuk ke terbaik maupun dari skor terbaik ke terburuk.
- **Pencarian berdasarkan tanggal (*searching*)** untuk melihat rincian catatan pada hari tertentu secara instan.

### Batasan
- Standar kebutuhan tidur ideal ditetapkan secara tetap sebesar `8.0` jam per hari, dan evaluasi bersifat pemantauan mandiri (bukan alat diagnosis medis).
- Data disimpan sementara di memori utama (`array of struct` berkapasitas `MAX_DATA = 31` hari) tanpa basis data eksternal, penyimpanan file permanen, koneksi jaringan, atau antarmuka grafis (GUI).
- Format pencarian tanggal menggunakan pencocokan teks eksak sesuai format input (`DD-MM-YYYY`).

---

## 3. Rancangan Data dan Pembagian Fungsi

### Rancangan Data (`CatatanTidur`)
Setiap catatan tidur harian direpresentasikan menggunakan `typedef struct` yang disimpan dalam array berkapasitas `MAX_DATA = 31`:
```c
typedef struct {
    char tanggal[15];
    float durasiJam;
    int skalaSegar;      // Skala 1 - 5
    float utangTidur;    // Hasil pengolahan
    float skorKualitas;  // Hasil pengolahan (0 - 100)
    char status[20];     // "Optimal", "Kurang Tidur", "Kelelahan Kritis"
} CatatanTidur;
```
### Pembagian Fungsi di Luar ```main()``` 
Program dipecah menjadi 6 fungsi.

1. `hitungEvaluasi()`, Menghitung nilai `utangTidur`, `skorKualitas` (bobot 60 poin durasi + 40 poin kesegaran), serta menentukan kategori `status` otomatis.
2. `tambahData()`, Memvalidasi kapasitas array (`< 31`), membaca tanggal serta memvalidasi rentang input `durasiJam` (`0.1-24`) dan `skalaSegar` (`1-5`).
3. `tamapilkanRekap()`, menampilkan seluruh catatan tidur dalam format tabel, beserta rata rata durasi dan total akumulasi utang tidur.
4. `urutkanData()`, mengurutkan data bedasarkan `skorKualitas` menggunakan *Selection Sort*, baik secara menaik(Terburuk -> Terbaik) maupun menurun(Terbaik -> Terburuk).
5. `cariData()`, Mencari catatan tidur berdasarkan `tanggal` menggunakan *Linear Search* dan menampilkan detail datanya jika ditemukan.
6. `muatContoh()`, Mengisi 5 data contoh awal ke dalam  array untuk mempengaruhi demonstrasi fitur program.

## 4. Alur Algoritma dan Alasan Pemilihan *Sorting & Searching*

### Alur Utama Program
Saat dijalankan, program memulai dalam kondisi array kosong (`jumlah =0`) dan menjalankan perulangan `do-while` yang menampilkan menu `0-6` hingga pengguna memilih `0` (keluar). Setiap input angka menu dan isian data divalidasi menggunakan pemeriksaan nilai kembalian `scanf` disertai pembersih input buffer (`while (getchar() !='\n');`)agar tidak terjadi *infinite loop* saat pengguna salah memasukkan karakter huruf.

## Pemilihan Algoritma Sorting: Selection Sort (Ascending & Descending)
- Cara kerja: Pada setiap iterasi posisi `i`, program mencari indeks dengan nilai `skorKualitas` terkecil (untuk urutan terburuk ke terbaik) atau terbesar (untuk urutan terbaik ke terburuk) dari sisa elemen `i+1` hingga `jumlah-1`, lalu menukar posisi `data[i]` dengan `data[targetIdx]`.
- Alasan pemilihan: Implementasinya sederhana, tidak membutuhkan memori array tambahan (in-place), dan bekerja sangat cepat untuk ukuran data skala kecil (`MAX_DATA = 31`).

## Pemilihan Algoritma Searching: Linear Search
- Cara kerja: Program meminta pengguna memasukkan string `tanggal` target (`DD-MM-YYYY`), lalu memeriksa setiap elemen `data[i].tanggal` secara berurutan dari indeks `0` hingga `jumlah-1 `menggunakan fungsi `strcmp`.
- Alasan pemilihan: Data catatan tidur di dalam array tidak selalu dalam keadaan terurut berdasarkan tanggal (terutama setelah pengguna menjalankan fitur pengurutan berdasarkan `skorKualitas`). Linear Search dapat langsung mencari data pada kondisi array acak sekalipun tanpa mewajibkan pengurutan tanggal terlebih dahulu.

## 5. Ringkasan Hasil Pengujian
Berdasarkan 7 skenario uji pada [pengujian.md](pengujian.md), seluruh fitur utama dan validasi (kondisi data kosong, tambah data valid, rekap dan akumulasi utang tidur, pencarian tanggal ditemukan, pencarian tanggal tidak ditemukan, Selection Sort dua arah dari urutan acak, input huruf pada menu, serta input angka di luar rentang valid) berjalan sesuai harapan tanpa error atau warning saat dikompilasi dengan `gcc -Wall -Wextra`.
