#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_CATATAN 31      // Kapasitas maksimal (syarat min. 20 data)
#define TARGET_TIDUR 8.0f   // Standar tidur ideal 8 jam/hari

// Struktur data entitas catatan tidur harian
typedef struct {
    int idHari;
    char tanggal[15];       // Format: DD-MM-YYYY
    int jamMulaiTidur;      // Format 24 jam (0 - 23)
    float durasiJam;        // Durasi tidur (0.1 - 24.0)
    int frekuensiTerbangun; // Jumlah terbangun di malam hari
    int skalaSegar;         // Skala 1 (sangat lelah) - 5 (sangat segar)
    
    // Atribut hasil pengolahan data
    float utangTidur;
    float skorKualitas;
    char status[25];
} CatatanTidur;

// Fungsi bantu membersihkan sisa karakter newline di input buffer
void bersihkanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// 1. FUNGSI PENGOLAHAN DATA BERMAKNA
void evaluasiTidur(CatatanTidur *c) {
    // Hitung utang tidur
    if (c->durasiJam < TARGET_TIDUR) {
        c->utangTidur = TARGET_TIDUR - c->durasiJam;
    } else {
        c->utangTidur = 0.0f;
    }

    // Hitung poin durasi (maksimal 60)
    float poinDurasi = (c->durasiJam / TARGET_TIDUR) * 60.0f;
    if (poinDurasi > 60.0f) {
        poinDurasi = 60.0f;
    }

    // Hitung poin kesegaran (maksimal 40) & penalti terbangun
    float poinSegar = (c->skalaSegar / 5.0f) * 40.0f;
    float penalti = c->frekuensiTerbangun * 5.0f;

    c->skorKualitas = poinDurasi + poinSegar - penalti;
    if (c->skorKualitas < 0.0f) {
        c->skorKualitas = 0.0f;
    }

    // Penentuan kategori status
    if (c->skorKualitas >= 75.0f) {
        strcpy(c->status, "Optimal");
    } else if (c->skorKualitas >= 50.0f) {
        strcpy(c->status, "Kurang Tidur");
    } else {
        strcpy(c->status, "Kelelahan Kritis");
    }
}

// 2. FUNGSI TAMBAH DATA + VALIDASI RENTANG & KAPASITAS
void tambahCatatan(CatatanTidur data[], int *jumlah) {
    if (*jumlah >= MAX_CATATAN) {
        printf("\n[PERINGATAN] Kapasitas penyimpanan penuh (%d data)!\n", MAX_CATATAN);
        return;
    }

    CatatanTidur baru;
    baru.idHari = *jumlah + 1;

    printf("\n--- Tambah Catatan Tidur Hari ke-%d ---\n", baru.idHari);
    printf("Masukkan Tanggal (DD-MM-YYYY) : ");
    fgets(baru.tanggal, sizeof(baru.tanggal), stdin);
    baru.tanggal[strcspn(baru.tanggal, "\n")] = 0; // Hapus newline

    // Validasi Jam Mulai Tidur (0 - 23)
    do {
        printf("Jam Mulai Tidur (0 - 23)      : ");
        if (scanf("%d", &baru.jamMulaiTidur) != 1) {
            baru.jamMulaiTidur = -1;
        }
        bersihkanBuffer();
        if (baru.jamMulaiTidur < 0 || baru.jamMulaiTidur > 23) {
            printf("[ERROR] Jam harus berada di rentang 0 sampai 23!\n");
        }
    } while (baru.jamMulaiTidur < 0 || baru.jamMulaiTidur > 23);

    // Validasi Durasi Tidur (0.1 - 24.0 jam)
    do {
        printf("Durasi Tidur (jam, mis. 7.3)  : ");
        if (scanf("%f", &baru.durasiJam) != 1) {
            baru.durasiJam = -1.0f;
        }
        bersihkanBuffer();
        if (baru.durasiJam <= 0.0f || baru.durasiJam > 24.0f) {
            printf("[ERROR] Durasi tidur harus di antara 0.1 hingga 24 jam!\n");
        }
    } while (baru.durasiJam <= 0.0f || baru.durasiJam > 24.0f);

    // Validasi Frekuensi Terbangun (>= 0)
    do {
        printf("Frekuensi Terbangun Malam Ini : ");
        if (scanf("%d", &baru.frekuensiTerbangun) != 1) {
            baru.frekuensiTerbangun = -1;
        }
        bersihkanBuffer();
        if (baru.frekuensiTerbangun < 0) {
            printf("[ERROR] Frekuensi tidak boleh negatif!\n");
        }
    } while (baru.frekuensiTerbangun < 0);

    // Validasi Skala Kesegaran (1 - 5)
    do {
        printf("Skala Kesegaran Bangun (1-5)  : ");
        if (scanf("%d", &baru.skalaSegar) != 1) {
            baru.skalaSegar = -1;
        }
        bersihkanBuffer();
        if (baru.skalaSegar < 1 || baru.skalaSegar > 5) {
            printf("[ERROR] Skala kesegaran harus 1 sampai 5!\n");
        }
    } while (baru.skalaSegar < 1 || baru.skalaSegar > 5);

    // Proses perhitungan otomatis
    evaluasiTidur(&baru);
    data[*jumlah] = baru;
    (*jumlah)++;

    printf("\n[SUKSES] Data berhasil disimpan! Status: %s (Skor: %.1f | Utang: %.1f jam)\n",
           baru.status, baru.skorKualitas, baru.utangTidur);
}

// 3. FUNGSI TAMPILKAN DATA & REKAP STATISTIK
void tampilkanRekap(CatatanTidur data[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[INFO] Belum ada data catatan tidur yang tersimpan.\n");
        return;
    }

    float totalDurasi = 0.0f;
    float totalUtang = 0.0f;
    int hariKritis = 0;

    printf("\n=========================================================================================\n");
    printf("%-4s | %-11s | %-6s | %-7s | %-6s | %-6s | %-8s | %-17s\n",
           "No", "Tanggal", "Mulai", "Durasi", "Bangun", "Utang", "Skor", "Status");
    printf("-----------------------------------------------------------------------------------------\n");

    for (int i = 0; i < jumlah; i++) {
        printf("%-4d | %-11s | %02d:00  | %4.1f j  | %3dx   | %4.1f j | %6.1f   | %-17s\n",
               data[i].idHari,
               data[i].tanggal,
               data[i].jamMulaiTidur,
               data[i].durasiJam,
               data[i].frekuensiTerbangun,
               data[i].utangTidur,
               data[i].skorKualitas,
               data[i].status);

        totalDurasi += data[i].durasiJam;
        totalUtang += data[i].utangTidur;
        if (strcmp(data[i].status, "Kelelahan Kritis") == 0) {
            hariKritis++;
        }
    }
    printf("=========================================================================================\n");
    printf("RINGKASAN ANALISIS (%d Hari):\n", jumlah);
    printf("- Rata-rata Durasi Tidur : %.2f jam/hari\n", totalDurasi / jumlah);
    printf("- Akumulasi Utang Tidur  : %.2f jam\n", totalUtang);
    printf("- Jumlah Hari Kritis     : %d hari\n", hariKritis);
    
    if (totalUtang > 10.0f) {
        printf("- Rekomendasi            : [WASPADA] Utang tidur tinggi! Segera jadwalkan tidur 8-9 jam.\n");
    } else {
        printf("- Rekomendasi            : [BAIK] Pola tidur masih dalam batas terkendali.\n");
    }
}

// 4. FUNGSI SORTING MANDIRI (Selection Sort)
void urutkanCatatan(CatatanTidur data[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[INFO] Data kosong, tidak ada yang dapat diurutkan.\n");
        return;
    }

    int mode;
    printf("\n--- Pilihan Pengurutan ---\n");
    printf("1. Urutkan dari Durasi Tidur Tersingkat (Terburuk ke Terbaik)\n");
    printf("2. Urutkan dari Skor Kualitas Tertinggi (Terbaik ke Terburuk)\n");
    printf("Pilih mode (1-2): ");
    scanf("%d", &mode);
    bersihkanBuffer();

    if (mode != 1 && mode != 2) {
        printf("[ERROR] Pilihan pengurutan tidak valid!\n");
        return;
    }

    // Implementasi algoritma Selection Sort
    for (int i = 0; i < jumlah - 1; i++) {
        int idxTarget = i;
        for (int j = i + 1; j < jumlah; j++) {
            if (mode == 1) {
                if (data[j].skorKualitas < data[idxTarget].skorKualitas) {
                    idxTarget = j;
                }
            } else {
                if (data[j].skorKualitas > data[idxTarget].skorKualitas) {
                    idxTarget = j;
                }
            }
        }
        if (idxTarget != i) {
            CatatanTidur temp = data[i];
            data[i] = data[idxTarget];
            data[idxTarget] = temp;
        }
    }

    printf("\n[SUKSES] Data berhasil diurutkan!\n");
    tampilkanRekap(data, jumlah);
}

// 5. FUNGSI SEARCHING MANDIRI (Linear Search)
void cariCatatan(CatatanTidur data[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[INFO] Data kosong, pencarian tidak dapat dilakukan.\n");
        return;
    }

    int mode;
    char kataKunci[25];
    int ditemukan = 0;

    printf("\n--- Pilihan Pencarian ---\n");
    printf("1. Cari berdasarkan Tanggal (contoh: 02-12-2026)\n");
    printf("2. Cari berdasarkan Status (contoh: Kritis / Optimal)\n");
    printf("Pilih mode (1-2): ");
    scanf("%d", &mode);
    bersihkanBuffer();

    if (mode != 1 && mode != 2) {
        printf("[ERROR] Pilihan pencarian tidak valid!\n");
        return;
    }

    printf("Masukkan kata kunci pencarian: ");
    fgets(kataKunci, sizeof(kataKunci), stdin);
    kataKunci[strcspn(kataKunci, "\n")] = 0;

    printf("\nHasil Pencarian untuk \"%s\":\n", kataKunci);
    printf("-----------------------------------------------------------------------------------------\n");

    // Implementasi algoritma Linear Search
    for (int i = 0; i < jumlah; i++) {
        int cocok = 0;
        if (mode == 1 && strcmp(data[i].tanggal, kataKunci) == 0) {
            cocok = 1;
        } else if (mode == 2 && strstr(data[i].status, kataKunci) != NULL) {
            cocok = 1;
        }

        if (cocok) {
            printf("Hari ke-%d | Tgl: %s | Durasi: %.1f jam | Utang: %.1f jam | Skor: %.1f | Status: %s\n",
                   data[i].idHari, data[i].tanggal, data[i].durasiJam,
                   data[i].utangTidur, data[i].skorKualitas, data[i].status);
            ditemukan++;
        }
    }

    if (ditemukan == 0) {
        printf("[INFO] Tidak ditemukan catatan tidur yang sesuai dengan \"%s\".\n", kataKunci);
    } else {
        printf("-----------------------------------------------------------------------------------------\n");
        printf("Total ditemukan: %d catatan.\n", ditemukan);
    }
}

// 6. FUNGSI OPSIONAL: MUAT 5 DATA CONTOH UNTUK DEMO
void muatDataContoh(CatatanTidur data[], int *jumlah) {
    CatatanTidur contoh[5] = {
        {1, "28-11-2026", 23, 7.5f, 0, 4, 0, 0, ""},
        {2, "29-11-2026", 1,  4.5f, 2, 2, 0, 0, ""},
        {3, "30-11-2026", 22, 8.0f, 0, 5, 0, 0, ""},
        {4, "01-12-2026", 2,  3.5f, 3, 1, 0, 0, ""},
        {5, "02-12-2026", 0,  6.0f, 1, 3, 0, 0, ""}
    };

    for (int i = 0; i < 5; i++) {
        evaluasiTidur(&contoh[i]);
        data[i] = contoh[i];
    }
    *jumlah = 5;
    printf("\n[SUKSES] 5 data contoh berhasil dimuat untuk demonstrasi!\n");
}

// --- FUNGSI UTAMA (MAIN) DI BAGIAN PALING BAWAH ---
int main() {
    CatatanTidur daftarTidur[MAX_CATATAN];
    int jumlahData = 0; // Mulai benar-benar dari 0 (kosong)
    int pilihan;

    do {
        printf("\n======================================================\n");
        printf("   SLEEP DEBT TRACKER - EVALUASI KEBIASAAN TIDUR\n");
        printf("======================================================\n");
        printf("Data tersimpan: %d / %d hari\n", jumlahData, MAX_CATATAN);
        printf("1. Tambah Catatan Tidur Baru\n");
        printf("2. Tampilkan Rekap & Analisis Utang Tidur\n");
        printf("3. Urutkan Catatan (Selection Sort)\n");
        printf("4. Cari Catatan (Linear Search)\n");
        printf("5. Muat 5 Data Contoh (Untuk Demo Cepat)\n");
        printf("0. Keluar Program\n");
        printf("------------------------------------------------------\n");
        printf("Pilih menu (0-5): ");

        // Validasi input menu agar tidak infinite loop jika diisi huruf
        if (scanf("%d", &pilihan) != 1) {
            printf("[ERROR] Input harus berupa angka!\n");
            bersihkanBuffer();
            pilihan = -1;
            continue;
        }
        bersihkanBuffer();

        switch (pilihan) {
            case 1:
                tambahCatatan(daftarTidur, &jumlahData);
                break;
            case 2:
                tampilkanRekap(daftarTidur, jumlahData);
                break;
            case 3:
                urutkanCatatan(daftarTidur, jumlahData);
                break;
            case 4:
                cariCatatan(daftarTidur, jumlahData);
                break;
            case 5:
                muatDataContoh(daftarTidur, &jumlahData);
                break;
            case 0:
                printf("\nTerima kasih telah menggunakan SleepDebtTracker. Jaga kesehatan!\n");
                break;
            default:
                printf("[ERROR] Pilihan menu tidak valid! Silakan pilih 0-5.\n");
        }
    } while (pilihan != 0);

    return 0;
}