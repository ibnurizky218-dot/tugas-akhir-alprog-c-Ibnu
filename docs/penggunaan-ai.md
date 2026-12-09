# Catatan Penggunaan Kecerdasan Buatan (AI)
Dokumen ini mencatat secara transparan mengenai pemanfaatan alat bantu Kecerdasan Buatan (*Generative AI*, yaitu **Google Gemini**) selama proses perancangan, implementasi kode, dan penyusunan dokumentasi tugas akhir.

## Interaksi 1 — Penyederhanaan Struktur Data `CatatanTidur` & Alur Program (`docs/rancangan.md` & `src/main.c`)
- **Pertanyaan / Perintah (*Prompt*):**  
  "Bagaimana cara membuat struktur data C untuk aplikasi pencatat utang tidur (Sleep Debt Tracker) berbasis terminal agar atributnya simpel tetapi tetap bisa menghitung utang tidur otomatis, mengurutkan skor kualitas, dan mencari tanggal?"
- **Ringkasan Keluaran AI:**  
  AI menyarankan penggunaan `typedef struct` bernama `CatatanTidur` yang dipadatkan menjadi 6 atribut inti (`tanggal`, `durasiJam`, `skalaSegar`, `utangTidur`, `skorKualitas`, dan `status`) dengan kapasitas array `MAX_DATA = 31`, serta memisahkan fungsi pengolahan matematis ke dalam `hitungEvaluasi()` dan menempatkan pemuatan 5 data contoh pada menu tersendiri agar kondisi array kosong tetap dapat diuji sejak awal program dijalankan.
 **Bagian yang Diterima, Diubah, atau Ditolak:**  
  - **Diterima:** Penggunaan 6 atribut inti pada `CatatanTidur`, pemisahan fungsi `hitungEvaluasi()` untuk perhitungan otomatis utang tidur (dari target 8,0 jam) dan indeks kualitas tidur (0–100), serta penempatan fungsi `main()` di bagian paling bawah.
  - **Diubah:** Menambahkan opsi pengurutan dua arah secara langsung pada menu utama (Menu 3 untuk urutan skor terburuk ke terbaik dan Menu 4 untuk urutan skor terbaik ke terburuk) melalui satu fungsi `urutkanData()` berparameter `ascending`.
  - **Ditolak:** Rancangan awal yang langsung memuat 5 data contoh secara otomatis saat program pertama kali dibuka ditolak, karena menyulitkan pengujian skenario kondisi array kosong; fitur muat contoh dipindahkan ke Menu 6.
 **Cara Memeriksa Hasilnya:**  
  Menyusun diagram alir (*flowchart*) untuk alur utama (`main`) dan fungsi evaluasi (`hitungEvaluasi`), lalu memeriksa kesesuaian tipe data dan alur pemanggilan fungsi pada kode sumber `src/main.c`.

## Interaksi 2 — *Debugging* Input Buffer, Validasi Rentang, & Kriteria Pengurutan (`src/main.c`)
 - **Pertanyaan / Perintah (*Prompt*):**  
  "Mengapa saat memasukkan huruf pada menu angka program mengalami infinite loop, input teks tanggal kadang terlewati setelah scanf angka, dan urutan skor kualitas pada Selection Sort sempat tidak sejajar?"
 - **Ringkasan Keluaran AI:**  
  AI mengidentifikasi 3 penyebab masalah: (1) `scanf("%d", &menu)` yang gagal membaca huruf menyisakan karakter tersebut di *stdin* sehingga perulangan `do-while` terus berulang tanpa jeda, (2) sisa karakter *newline* (`\n`) di *input buffer* langsung terbaca oleh input string berikutnya, dan (3) kriteria pembandingan *Selection Sort* sebelumnya membandingkan `durasiJam` alih-alih `skorKualitas`.
 **Bagian yang Diterima, Diubah, atau Ditolak:**  
  - **Diterima:** Pengecekan nilai kembalian `if (scanf("%d", &menu) != 1)` disertai pembersih *buffer* `while (getchar() != '\n');`, penggunaan format pembacaan string `scanf(" %14[^\n]", ...)` yang aman dari sisa spasi/*newline*, serta penyeragaman kriteria *Selection Sort* agar sepenuhnya membandingkan `skorKualitas`.
  - **Diubah:** Menyesuaikan batas validasi input `durasiJam` menjadi rentang `0.1` hingga `24` jam dan `skalaSegar` pada rentang `1` hingga `5` dengan pesan peringatan `[ERROR]` yang jelas.
- **Cara Memeriksa Hasilnya:**  
  Melakukan kompilasi ulang di VS Code menggunakan perintah `gcc -Wall -Wextra src/main.c -o sleep_tracker.exe` tanpa *warning*, lalu menguji langsung di terminal dengan memasukkan huruf `abc`, angka di luar menu (`9`), nilai durasi negatif (`-2`), dan menguji pengurutan dua arah pada 6 data catatan tidur.

## 3. Sumber Belajar Pendukung Lainnya
Selain berdiskusi dengan AI, proses penulisan kode program dan logika algoritma di `src/main.c` juga merujuk pada materi perkuliahan Algoritma dan Pemrograman serta dokumentasi referensi Bahasa C (**W3Schools C Tutorial**) untuk memahami konsep dasar Bahasa C, khususnya pada materi:
- **C Structures (`typedef struct`):** Cara mendefinisikan tipe data bentukan `CatatanTidur`, membuat *array of struct*, serta meneruskan alamat memori struct melalui *pointer* (`CatatanTidur *c`).
- **C Strings (`<string.h>`):** Penggunaan fungsi `strcpy()` untuk mengisi label kategori status (`Optimal`, `Kurang Tidur`, `Kelelahan Kritis`) dan `strcmp()` untuk pencocokan teks tanggal pada fitur pencarian.
- **C Loops & Input Validation (`do-while`, `for`, `getchar`):** Penerapan perulangan menu utama, validasi rentang angka, dan pembersihan *input buffer* standar.
- **Algoritma *Selection Sort* dan *Linear Search*:** Konsep pencarian indeks nilai ekstrem untuk pengurutan menaik maupun menurun pada `urutkanData()` serta penelusuran sekuensial pada array acak untuk `cariData()`.

## 4. Pernyataan Integritas Akademik
Saya menggunakan AI (Google Gemini) dalam tugas ini. Bantuan yang saya peroleh adalah diskusi penyederhanaan atribut struktur data `CatatanTidur`, identifikasi penyebab *bug* *input buffer* serta kriteria pengurutan pada kode Bahasa C (*code review*), dan penyusunan kerangka format dokumentasi di folder `docs/`; bagian yang terpengaruh adalah perancangan struktur data dan diagram alir pada `docs/rancangan.md`, perbaikan validasi input serta logika pengurutan dua arah pada `src/main.c`, dan kelengkapan dokumen laporan pada folder `docs/`; kontribusi saya adalah merumuskan ide dan konteks masalah kebiasaan tidur mahasiswa, melakukan wawancara singkat (*empathize*), menyusun formula perhitungan utang tidur serta indeks kualitas tidur, menulis dan menguji keseluruhan kode program di Visual Studio Code, mengoreksi detail dokumentasi agar sesuai dengan kode sumber, serta menyusun pengujian dan video presentasi secara mandiri; dan cara saya memeriksa hasilnya adalah dengan meng-compile ulang program menggunakan `gcc -Wall -Wextra` hingga bebas dari *error* maupun *warning*, menjalankan pengujian langsung pada 7 kasus uji di terminal, serta menghitung ulang secara manual kesesuaian utang tidur, skor kualitas, rata-rata tidur, dan urutan data.
