#include <stdio.h>
#include <string.h>

#define MAX_DATA 31       // Kapasitas data yang dapat di tampung
#define TARGET_TIDUR 8.0f // Standar tidur ideal 8 jam

typedef struct {
    char tanggal[15];
    float durasiJam;
    int skalaSegar;      // Skala 1 - 5
    float utangTidur;    // Hasil pengolahan
    float skorKualitas;  // Hasil pengolahan (0 - 100)
    char status[20];     // "Optimal", "Kurang Tidur", "Kritis"
} CatatanTidur;

// 1. FUNGSI PENGOLAHAN DATA (Hitung Utang, Skor, & Status)
void hitungEvaluasi(CatatanTidur *c) {
    c->utangTidur = (c->durasiJam < TARGET_TIDUR) ? (TARGET_TIDUR - c->durasiJam) : 0.0f;

    float poinDurasi = (c->durasiJam / TARGET_TIDUR) * 60.0f;
    if (poinDurasi > 60.0f) poinDurasi = 60.0f;
    float poinSegar = (c->skalaSegar / 5.0f) * 40.0f;

    c->skorKualitas = poinDurasi + poinSegar;

    if (c->skorKualitas >= 75.0f) strcpy(c->status, "Optimal");
    else if (c->skorKualitas >= 50.0f) strcpy(c->status, "Kurang Tidur");
    else strcpy(c->status, "Kelelahan Kritis");
}

// 2. FUNGSI TAMBAH DATA + VALIDASI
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

// 3. FUNGSI TAMPILKAN REKAP & STATISTIK
void tampilkanRekap(CatatanTidur data[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[INFO] Belum ada data tersimpan.\n");
        return;
    }

    float totalDurasi = 0, totalUtang = 0;
    printf("\n====================================================================\n");
    printf("%-4s | %-11s | %-7s | %-7s | %-6s | %-17s\n", "No", "Tanggal", "Durasi", "Utang", "Skor", "Status");
    printf("--------------------------------------------------------------------\n");

    for (int i = 0; i < jumlah; i++) {
        printf("%-4d | %-11s | %4.1f j  | %4.1f j  | %5.1f  | %-17s\n",
               i + 1, data[i].tanggal, data[i].durasiJam, data[i].utangTidur, data[i].skorKualitas, data[i].status);
        totalDurasi += data[i].durasiJam;
        totalUtang += data[i].utangTidur;
    }
    printf("====================================================================\n");
    printf("Rata-rata Tidur: %.2f jam | Total Utang Tidur: %.2f jam\n", totalDurasi / jumlah, totalUtang);
}

// 4. FUNGSI SORTING (Selection Sort: Skor Terburuk ke Terbaik)
void urutkanData(CatatanTidur data[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[INFO] Data kosong, tidak bisa diurutkan.\n");
        return;
    }

    for (int i = 0; i < jumlah - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < jumlah; j++) {
            if (data[j].skorKualitas < data[minIdx].skorKualitas) {
                minIdx = j;
            }
        }
        CatatanTidur temp = data[i];
        data[i] = data[minIdx];
        data[minIdx] = temp;
    }
    printf("\n[SUKSES] Data diurutkan dari Skor Terburuk ke Terbaik:\n");
    tampilkanRekap(data, jumlah);
}

// 5. FUNGSI SORTING (Selection Sort: Skor Terbaik ke Terburuk)
void urutkanData2(CatatanTidur data[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[INFO] Data kosong, tidak bisa diurutkan.\n");
        return;
    }

    for (int i = 0; i < jumlah - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < jumlah; j++) {
            if (data[j].skorKualitas > data[minIdx].skorKualitas) {
                minIdx = j;
            }
        }
        CatatanTidur temp = data[i];
        data[i] = data[minIdx];
        data[minIdx] = temp;
    }
    printf("\n[SUKSES] Data diurutkan dari Skor Terbaik ke Terburuk:\n");
    tampilkanRekap(data, jumlah);
}

// 6. FUNGSI SEARCHING (Linear Search berdasarkan Tanggal)
void cariData(CatatanTidur data[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[INFO] Data kosong, tidak bisa mencari.\n");
        return;
    }

    char cariTgl[15];
    int ketemu = 0;
    printf("\nMasukkan Tanggal yang dicari (DD-MM-YYYY): ");
    scanf(" %14[^\n]", cariTgl);

    for (int i = 0; i < jumlah; i++) {
        if (strcmp(data[i].tanggal, cariTgl) == 0) {
            printf("\n[DITEMUKAN] Tgl: %s | Durasi: %.1f j | Utang: %.1f j | Skor: %.1f (%s)\n",
                   data[i].tanggal, data[i].durasiJam, data[i].utangTidur, data[i].skorKualitas, data[i].status);
            ketemu = 1;
        }
    }
    if (!ketemu) printf("\n[INFO] Catatan tanggal %s tidak ditemukan.\n", cariTgl);
}

// 7. FUNGSI MUAT 5 DATA CONTOH (Untuk Demo)
void muatContoh(CatatanTidur data[], int *jumlah) {
    CatatanTidur contoh[5] = {
        {"01-12-2026", 7.5f, 4, 0, 0, ""},
        {"02-12-2026", 4.5f, 2, 0, 0, ""},
        {"03-12-2026", 8.0f, 5, 0, 0, ""},
        {"04-12-2026", 3.5f, 1, 0, 0, ""},
        {"05-12-2026", 6.0f, 3, 0, 0, ""}
    };
    for (int i = 0; i < 5; i++) {
        hitungEvaluasi(&contoh[i]);
        data[i] = contoh[i];
    }
    *jumlah = 5;
    printf("\n[SUKSES] 5 data contoh dimuat!\n");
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
            case 2: tampilkanRekap(daftar, jumlah); break;
            case 3: urutkanData(daftar, jumlah); break;
            case 4: urutkanData2(daftar, jumlah); break;
            case 5: cariData(daftar, jumlah); break;
            case 6: muatContoh(daftar, &jumlah); break;
            case 0: printf("Program selesai.\n"); break;
            default: printf("[ERROR] Menu tidak valid!\n");
        }
    } while (menu != 0);

    return 0;
}