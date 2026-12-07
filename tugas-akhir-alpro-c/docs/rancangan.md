# Rancangan : Sistem Rekap & Evaluasi Kebiasaan Tidur (Sleep Debt Tracker)

## 1.Rancangan Flowchart

### A. Flowchart Alur Utama

<<<<<<< HEAD
![Flowchart Alur Utama](./flowchart-main.png)

### B. Flowchart Evaluasi Tidur

![Flowchart Evaluasi Tidur](./flowchart-evaluasi.png)
=======
![Flowchart Alur Utama](./image.png)

### B. Flowchart Evaluasi Tidur

![Flowchart Evaluasi Tidur](./image-1.png)
>>>>>>> 9443b713931feafe2720af98c76a3c99489c8b3c

## 2. Rancangan Struct
```c
#define MAX_DATA 31         // Kapasitas maksimal 31 hari (syarat min. 20 data)
#define TARGET_TIDUR 8.0f   // Standar kebutuhan tidur ideal 8 jam/hari

typedef struct {
    char tanggal[15];       // Tanggal pencatatan (format: DD-MM-YYYY)
    float durasiJam;        // Total durasi tidur dalam satuan jam (0.1 - 24.0)
    int skalaSegar;         // Skala kesegaran saat bangun (1 - 5)
    float utangTidur;       // Hasil hitung selisih dari target 8.0 jam
    float skorKualitas;     // Hasil hitung indeks kualitas tidur (0 - 100)
    char status[20];        // Kategori ("Optimal", "Kurang Tidur", "Kelelahan Kritis")
} CatatanTidur;
```

## 3. Daftar Fungsi

**Kelompok pengolahan Data**
   - ```void hitungEvaluasi(CatatanTidur *c)```
     Menghitung utang tidur harian (```utangTidur```), indeks kualitas tidur (```skorKualitas``` skala 0–100), serta menetapkan label ```status``` secara otomatis.

   - ```void tambahData(CatatanTidur data[], int *jumlah)```
     Menerima input data tidur baru dari pengguna lengkap dengan validasi kapasitas penuh dan validasi rentang angka (```durasiJam``` 0.1–24 dan ```skalaSegar``` 1–5).
    
   - ``` void muatContoh(CatatanTidur data[], int *jumlah)```
     Memuat 5 data simulasi awal ke dalam array untuk mempermudah demonstrasi program.

**Kelompok Tampilan, Sorting, & Searching**
   - ```void tampilkanRekap(CatatanTidur data[], int jumlah)```
     Menampilkan seluruh catatan tidur dalam format tabel rapi beserta ringkasan statistik (rata-rata durasi tidur dan total akumulasi utang tidur).

   - ```void urutkanData(CatatanTidur data[], int jumlah, int ascending)```
     Mengimplementasikan algoritma Selection Sort secara manual untuk mengurutkan data berdasarkan skorKualitas dari terburuk ke terbaik (```ascending = 1```) maupun dari terbaik ke terburuk (```ascending = 0```).

   - ```void cariData(CatatanTidur data[], int jumlah)```
     Mengimplementasikan algoritma Linear Search untuk mencari dan menampilkan detail catatan tidur berdasarkan tanggal ```(DD-MM-YYYY)```.

## 4. Kode Non Final

```c
#include <stdio.h>
#include <string.h>

#define MAX_DATA 31
#define TARGET_TIDUR 8.0f

typedef struct {
    char tanggal[15];
    float durasiJam;
    int skalaSegar;
    float utangTidur;
    float skorKualitas;
    char status[20];
} CatatanTidur;

void hitungEvaluasi(CatatanTidur *c) {
    c->utangTidur = (c->durasiJam < TARGET_TIDUR) ? (TARGET_TIDUR - c->durasiJam) : 0.0f;
    float poinDurasi = (c->durasiJam / TARGET_TIDUR) * 60.0f;
    if (poinDurasi > 60.0f) poinDurasi = 60.0f;
    c->skorKualitas = poinDurasi + ((c->skalaSegar / 5.0f) * 40.0f);

    if (c->skorKualitas >= 75.0f) strcpy(c->status, "Optimal");
    else if (c->skorKualitas >= 50.0f) strcpy(c->status, "Kurang Tidur");
    else strcpy(c->status, "Kelelahan Kritis");
}

void tambahData(CatatanTidur data[], int *jumlah) {
    if (*jumlah >= MAX_DATA) {
        printf("\n[ERROR] Kapasitas penuh (%d data)!\n", MAX_DATA);
        return;
    }

    CatatanTidur baru;
    printf("\n--- Input Catatan Hari ke-%d ---\n", *jumlah + 1);
    printf("Tanggal (DD-MM-YYYY)      : ");
    scanf(" %14[^\n]", baru.tanggal);

    do {
        printf("Durasi Tidur (0.1 - 24 j) : ");
        scanf("%f", &baru.durasiJam);
        while (getchar() != '\n');
        if (baru.durasiJam <= 0 || baru.durasiJam > 24)
            printf("[ERROR] Durasi harus antara 0.1 - 24 jam!\n");
    } while (baru.durasiJam <= 0 || baru.durasiJam > 24);

    do {
        printf("Skala Kesegaran (1 - 5)   : ");
        scanf("%d", &baru.skalaSegar);
        while (getchar() != '\n');
        if (baru.skalaSegar < 1 || baru.skalaSegar > 5)
            printf("[ERROR] Skala harus antara 1 - 5!\n");
    } while (baru.skalaSegar < 1 || baru.skalaSegar > 5);

    hitungEvaluasi(&baru);
    data[*jumlah] = baru;
    (*jumlah)++;
    printf("[SUKSES] Tersimpan! Skor: %.1f | Status: %s\n", baru.skorKualitas, baru.status);
}

int main() {
    CatatanTidur daftar[MAX_DATA];
    int jumlah = 0, menu;

    do {
        printf("\n=== SLEEP DEBT TRACKER (%d/%d) ===\n", jumlah, MAX_DATA);
        printf("1. Tambah Catatan Tidur\n");
        printf("2. Tampilkan Rekap & Analisis\n");
        printf("3. Urutkan (Skor Terburuk -> Terbaik)\n");
        printf("4. Urutkan (skor Terbaik -> Terburuk)\n");
        printf("5. Cari berdasarkan Tanggal\n");
        printf("6. Muat 5 Data Contoh\n");
        printf("0. Keluar\n");
        printf("Pilih menu: ");

        if (scanf("%d", &menu) != 1) {
            printf("[ERROR] Masukkan angka!\n");
            while (getchar() != '\n');
            menu = -1;
            continue;
        }

        switch (menu) {
            case 1: tambahData(daftar, &jumlah); break;
            case 0: printf("Program selesai.\n"); break;
            default: printf("[ERROR] Menu tidak valid!\n");
        }
    } while (menu != 0);

    return 0;
}
```

## 5. Kendala Dan Upaya Perbaikan

- **Kendala:** pada Percobaan awal, pengurutan mode "Terburuk ke Terbaik" membandingkan ```durasiJam``` sehingga urutan kolom Status tidak sejajar dan berantakan apabila ada dua hari dengan durasi sama namun skala kesegaran berbeda.

<<<<<<< HEAD
- **Upaya Perbaikan:** Menyamakan kriteria perbandingan pada fungsi sorting agar sepenuh nya mengurutkan berdasarkan ```skorKualitas``` baik untuk urutan menaik maupun  menurun.
=======
- **Upaya Perbaikan:** Menyamakan kriteria perbandingan pada fungsi sorting agar sepenuh nya mengurutkan berdasarkan ```skorKualitas``` baik untuk urutan menaik maupun  menurun.
>>>>>>> 9443b713931feafe2720af98c76a3c99489c8b3c
