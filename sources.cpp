#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "Header.h"

/* ===================== FUNGSI BANTU ===================== */

void bacaString(const char *prompt, char *buf, int ukuran) {
    printf("%s", prompt);
    if (fgets(buf, ukuran, stdin) == NULL) { buf[0] = '\0'; return; }
    buf[strcspn(buf, "\r\n")] = '\0';
}

int bacaInt(const char *prompt) {
    char buf[32];
    bacaString(prompt, buf, sizeof(buf));
    return atoi(buf);
}

void garis(void) {
    printf("--------------------------------------------------------------\n");
}

void tekanEnter(void) {
    char buf[8];
    printf("\nTekan Enter untuk kembali ke menu...");
    fgets(buf, sizeof(buf), stdin);
}

int tanggalValid(int d, int m, int y) {
    int hariBulan[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (y < 2000 || y > 2100 || m < 1 || m > 12 || d < 1) return 0;
    if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0))
        return d <= 29;
    return d <= hariBulan[m - 1];
}

/* 1 kalau tanggal d-b-y sebelum tanggal hari ini (jam komputer) */
static int sudahLewat(int d, int b, int y) {
    time_t sekarang = time(NULL);
    struct tm *t = localtime(&sekarang);
    int hariIni = (t->tm_year + 1900) * 10000 + (t->tm_mon + 1) * 100 + t->tm_mday;
    return y * 10000 + b * 100 + d < hariIni;
}

/* hitung hari dari tanggal (rumus Sakamoto), hasil index hari: 0=Senin ... 6=Minggu */
static int hitungHari(int d, int m, int y) {
    static const int t[12] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    int w;
    if (m < 3) y -= 1;
    w = (y + y / 4 - y / 100 + y / 400 + t[m - 1] + d) % 7;   /* 0=Minggu, 1=Senin ... */
    return (w + 6) % 7;
}

/* ubah index hari (0=Senin ... 6=Minggu) menjadi nama hari */
static const char *namaHari(int index) {
    switch (index) {
        case 0:  return "Senin";
        case 1:  return "Selasa";
        case 2:  return "Rabu";
        case 3:  return "Kamis";
        case 4:  return "Jumat";
        case 5:  return "Sabtu";
        default: return "Minggu";
    }
}

/* baca tanggal "22-9-2026" (kalau diawali nama hari, nama hari diabaikan) */
static int parseTanggal(const char *s, int *d, int *b, int *y) {
    while (*s != '\0' && !isdigit((unsigned char)*s)) s++;
    return sscanf(s, "%d%*[-/ ]%d%*[-/ ]%d", d, b, y) == 3;
}

/* format tanggal tanpa nol di depan, contoh: 22-9-2026 */
static void formatTanggal(char *out, int d, int b, int y) {
    sprintf(out, "%d-%d-%d", d, b, y);
}

/* ===================== OPERASI PARENT (MEJA) ===================== */

/* head SLL parent disimpan di dalam fungsi ini.
 * static: nilainya tetap ada selama program berjalan.
 * Yang dikembalikan alamat head, supaya head bisa diubah. */
Meja **headMeja(void) {
    static Meja *head = NULL;
    return &head;
}

Meja *cariMeja(int nomor) {
    Meja *p = *headMeja();
    while (p != NULL) {
        if (p->nomor == nomor) return p;
        p = p->next;
    }
    return NULL;
}

void tambahMeja(void) {
    int nomor = bacaInt("Nomor meja : ");
    if (nomor <= 0) { printf("Nomor meja tidak valid!\n"); return; }
    if (cariMeja(nomor) != NULL) { printf("Meja %d sudah ada!\n", nomor); return; }

    int kap = bacaInt("Kapasitas (orang): ");
    if (kap <= 0) { printf("Kapasitas tidak valid!\n"); return; }

    Meja *baru = (Meja *)malloc(sizeof(Meja));
    if (baru == NULL) { printf("Memori penuh!\n"); return; }
    baru->nomor = nomor;
    baru->kapasitas = kap;
    baru->child = NULL;
    baru->next = NULL;

    /* sisip belakang */
    Meja **head = headMeja();
    if (*head == NULL) *head = baru;
    else {
        Meja *p = *head;
        while (p->next != NULL) p = p->next;
        p->next = baru;
    }
    printf("Meja %d berhasil ditambahkan.\n", nomor);
}

void hapusMeja(void) {
    int nomor = bacaInt("Nomor meja yang dihapus: ");
    Meja **head = headMeja();
    Meja *p = *head, *prev = NULL;
    while (p != NULL && p->nomor != nomor) { prev = p; p = p->next; }
    if (p == NULL) { printf("Meja tidak ditemukan!\n"); return; }

    /* hapus semua child dulu */
    Reservasi *r = p->child;
    while (r != NULL) {
        Reservasi *tmp = r;
        r = r->next;
        free(tmp);
    }
    if (prev == NULL) *head = p->next;
    else prev->next = p->next;
    free(p);
    printf("Meja %d beserta reservasinya berhasil dihapus.\n", nomor);
}

/* ===================== OPERASI CHILD (RESERVASI) ===================== */

/* cek bentrok: meja sama, tanggal sama, jam sama */
int bentrok(Meja *m, int d, int b, int y, const char *jam) {
    Reservasi *r = m->child;
    while (r != NULL) {
        if (r->tgl == d && r->bln == b && r->thn == y && strcmp(r->jam, jam) == 0)
            return 1;
        r = r->next;
    }
    return 0;
}

void tambahReservasi(void) {
    if (*headMeja() == NULL) { printf("Belum ada meja. Tambah meja dulu!\n"); return; }

    int nomor = bacaInt("Nomor meja yang dipesan: ");
    Meja *m = cariMeja(nomor);
    if (m == NULL) { printf("Meja tidak ditemukan!\n"); return; }

    char nama[50], jam[10];
    bacaString("Nama Reservasi : ", nama, sizeof(nama));
    if (strlen(nama) == 0) { printf("Nama tidak boleh kosong!\n"); return; }

    char tglInput[60], tglTeks[16];
    int h, d, b, y;

    bacaString("Tanggal Reservasi (cth: 22-9-2026): ", tglInput, sizeof(tglInput));
    if (!parseTanggal(tglInput, &d, &b, &y)) {
        printf("Format tidak valid! Gunakan contoh: 22-9-2026\n");
        return;
    }
    if (!tanggalValid(d, b, y)) { printf("Tanggal tidak valid!\n"); return; }
    if (sudahLewat(d, b, y)) {
        printf("Reservasi gagal! Tanggal sudah lewat (sebelum hari ini).\n");
        return;
    }
    h = hitungHari(d, b, y);          /* hari dihitung otomatis dari tanggal */

    bacaString("Jam (cth 19:00): ", jam, sizeof(jam));
    if (strlen(jam) == 0) { printf("Jam tidak boleh kosong!\n"); return; }

    if (bentrok(m, d, b, y, jam)) {
        formatTanggal(tglTeks, d, b, y);
        printf("Meja %d sudah dipesan pada %s jam %s!\n", nomor, tglTeks, jam);
        return;
    }

    Reservasi *baru = (Reservasi *)malloc(sizeof(Reservasi));
    if (baru == NULL) { printf("Memori penuh!\n"); return; }
    strcpy(baru->nama, nama);
    strcpy(baru->hari, namaHari(h));
    baru->tgl = d; baru->bln = b; baru->thn = y;
    strcpy(baru->jam, jam);
    baru->next = NULL;

    /* sisip belakang child */
    if (m->child == NULL) m->child = baru;
    else {
        Reservasi *r = m->child;
        while (r->next != NULL) r = r->next;
        r->next = baru;
    }
    formatTanggal(tglTeks, d, b, y);
    printf("\nReservasi berhasil!\n");
    printf("Nama Pemesan   : %s\n", nama);
    printf("Nomor Meja     : %d\n", nomor);
    printf("Hari Reservasi : %s, %s\n", baru->hari, tglTeks);
    printf("Jam            : %s\n", jam);
}

void batalReservasi(void) {
    int nomor = bacaInt("Nomor meja       : ");
    Meja *m = cariMeja(nomor);
    if (m == NULL) { printf("Meja tidak ditemukan!\n"); return; }

    char nama[50];
    bacaString("Nama pemesan yang dibatalkan: ", nama, sizeof(nama));

    Reservasi *r = m->child, *prev = NULL;
    while (r != NULL && strcmp(r->nama, nama) != 0) { prev = r; r = r->next; }
    if (r == NULL) { printf("Reservasi tidak ditemukan!\n"); return; }

    if (prev == NULL) m->child = r->next;
    else prev->next = r->next;
    free(r);
    printf("Reservasi atas nama %s dibatalkan.\n", nama);
}

/* ganti nama pemesan pada reservasi yang sudah ada */
void editNama(void) {
    int nomor = bacaInt("Nomor meja : ");
    Meja *m = cariMeja(nomor);
    if (m == NULL) { printf("Meja tidak ditemukan!\n"); return; }

    char lama[50], baru[50];
    bacaString("Nama pemesan lama : ", lama, sizeof(lama));

    Reservasi *r = m->child;
    while (r != NULL && strcmp(r->nama, lama) != 0) r = r->next;
    if (r == NULL) { printf("Reservasi tidak ditemukan!\n"); return; }

    bacaString("Nama pemesan baru : ", baru, sizeof(baru));
    if (strlen(baru) == 0) { printf("Nama tidak boleh kosong!\n"); return; }

    strcpy(r->nama, baru);
    printf("Nama reservasi berhasil diubah dari %s menjadi %s.\n", lama, baru);
}

/* hapus semua meja (parent) beserta semua reservasinya (child) */
void hapusMejaDanReservasi(void) {
    if (*headMeja() == NULL) { printf("Belum ada data meja.\n"); return; }

    int jumlahMeja = 0, jumlahReservasi = 0;
    Meja *m;
    for (m = *headMeja(); m != NULL; m = m->next) {
        jumlahMeja++;
        Reservasi *r;
        for (r = m->child; r != NULL; r = r->next) jumlahReservasi++;
    }

    char jawab[8];
    printf("Ada %d meja dan %d reservasi.\n", jumlahMeja, jumlahReservasi);
    bacaString("Yakin hapus semua meja dan reservasi? (ya/no): ", jawab, sizeof(jawab));
    if (jawab[0] != 'y' && jawab[0] != 'Y') { printf("Penghapusan dibatalkan.\n"); return; }

    bebaskanSemua();
    printf("%d meja dan %d reservasi berhasil dihapus.\n", jumlahMeja, jumlahReservasi);
}

/* ===================== TAMPIL & CARI ===================== */

void tampilSemua(void) {
    Meja *m = *headMeja();
    if (m == NULL) { printf("Belum ada data meja.\n"); return; }

    while (m != NULL) {
        garis();
        printf("MEJA %d  (Kapasitas: %d orang)\n", m->nomor, m->kapasitas);
        if (m->child == NULL) {
            printf("   [Belum ada reservasi]\n");
        } else {
            int no = 1;
            char tgl[16];
            Reservasi *r = m->child;
            printf("   %-3s %-18s %-8s %-12s %-6s\n",
                   "No", "Nama", "Hari", "Tanggal", "Jam");
            while (r != NULL) {
                formatTanggal(tgl, r->tgl, r->bln, r->thn);
                printf("   %-3d %-18s %-8s %-12s %-6s\n",
                       no++, r->nama, r->hari, tgl, r->jam);
                r = r->next;
            }
        }
        m = m->next;
    }
    garis();
}

/* tampilkan child (reservasi) dari satu parent (meja) saja */
void tampilChildMeja(void) {
    int nomor = bacaInt("Nomor meja: ");
    Meja *m = cariMeja(nomor);
    if (m == NULL) { printf("Meja tidak ditemukan!\n"); return; }

    garis();
    printf("MEJA %d  (Kapasitas: %d orang)\n", m->nomor, m->kapasitas);
    if (m->child == NULL) {
        printf("   [Belum ada reservasi]\n");
    } else {
        int no = 1;
        char tgl[16];
        Reservasi *r = m->child;
        printf("   %-3s %-18s %-8s %-12s %-6s\n",
               "No", "Nama", "Hari", "Tanggal", "Jam");
        while (r != NULL) {
            formatTanggal(tgl, r->tgl, r->bln, r->thn);
            printf("   %-3d %-18s %-8s %-12s %-6s\n",
                   no++, r->nama, r->hari, tgl, r->jam);
            r = r->next;
        }
    }
    garis();
}

void cariReservasi(void) {
    char nama[50];
    bacaString("Cari nama pemesan: ", nama, sizeof(nama));
    int ketemu = 0;
    Meja *m = *headMeja();
    while (m != NULL) {
        Reservasi *r = m->child;
        while (r != NULL) {
            if (strcmp(r->nama, nama) == 0) {
                char tgl[16];
                formatTanggal(tgl, r->tgl, r->bln, r->thn);
                printf("Meja %d | %s | %s, %s | Jam %s\n",
                       m->nomor, r->nama, r->hari, tgl, r->jam);
                ketemu = 1;
            }
            r = r->next;
        }
        m = m->next;
    }
    if (!ketemu) printf("Reservasi atas nama '%s' tidak ditemukan.\n", nama);
}

/* ===================== BERSIHKAN MEMORI ===================== */

void bebaskanSemua(void) {
    Meja **head = headMeja();
    while (*head != NULL) {
        Meja *m = *head;
        *head = m->next;
        Reservasi *r = m->child;
        while (r != NULL) {
            Reservasi *tmp = r;
            r = r->next;
            free(tmp);
        }
        free(m);
    }
}
