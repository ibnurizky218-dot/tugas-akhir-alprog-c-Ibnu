# Rancangan : Sistem Rekap & Evaluasi Kebiasaan Tidur (Sleep Debt Tracker)

## 1.Rancangan Flowchart

### A. Flowchart Alur Utama

![alt text](image.png)

### B. Flowcahrt

![alt text](image-1.png)

## 2. Rancangan Struck
#define MAX_DATA 31       // Kapasitas maksimal 31 hari (syarat min. 20 data)
#define TARGET_TIDUR 8.0f // Standar kebutuhan tidur ideal 8 jam/hari

typedef struct {
    char tanggal[15];    // Tanggal pencatatan (format: DD-MM-YYYY)
    float durasiJam;     // Total durasi tidur dalam satuan jam (0.1 - 24.0)
    int skalaSegar;      // Skala kesegaran saat bangun (1 - 5)
    float utangTidur;    // Hasil hitung selisih dari target 8.0 jam
    float skorKualitas;  // Hasil hitung indeks kualitas tidur (0 - 100)
    char status[20];     // Kategori ("Optimal", "Kurang Tidur", "Kelelahan Kritis")
} CatatanTidur;

