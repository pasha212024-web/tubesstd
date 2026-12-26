#ifndef HEADER_H_INCLUDED
#define HEADER_H_INCLUDED


/* ===================== STRUKTUR DATA ===================== */

/* CHILD : data reservasi */
typedef struct Reservasi {
    char nama[50];
    char hari[15];
    int  tgl, bln, thn;
    char jam[10];
    struct Reservasi *next;
} Reservasi;

/* PARENT : data meja, punya SLL child (reservasi) */
typedef struct Meja {
    int nomor;
    int kapasitas;
    Reservasi *child;
    struct Meja *next;
} Meja;

/* ===================== FUNGSI BANTU ===================== */
void bacaString(const char *prompt, char *buf, int ukuran);
int  bacaInt(const char *prompt);
void garis(void);
void tekanEnter(void);
int  tanggalValid(int d, int m, int y);

/* ===================== OPERASI PARENT (MEJA) ===================== */
Meja **headMeja(void);
Meja *cariMeja(int nomor);
void tambahMeja(void);
void hapusMeja(void);

/* ===================== OPERASI CHILD (RESERVASI) ===================== */
int  bentrok(Meja *m, int d, int b, int y, const char *jam);
void tambahReservasi(void);
void batalReservasi(void);
void editNama(void);
void hapusMejaDanReservasi(void);

/* ===================== TAMPIL & CARI ===================== */
void tampilSemua(void);
void tampilChildMeja(void);
void cariReservasi(void);

/* ===================== BERSIHKAN MEMORI ===================== */
void bebaskanSemua(void);

#endif /* RESERVASI_H */
