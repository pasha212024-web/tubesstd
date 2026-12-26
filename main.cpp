#include <stdio.h>
#include <stdlib.h>
#include "Header.h"

int main(void) {
    int pilih;
    do {
        system("cls");
        printf("==============================================\n");
        printf("          PROGRAM RESERVASI CAFE\n");
        printf("==============================================\n");
        printf(" 1. Tambah Meja\n");
        printf(" 2. Pesan Meja (Reservasi)\n");
        printf(" 3. Tampilkan Semua Meja & Reservasi\n");
        printf(" 4. Cari Reservasi\n");
        printf(" 5. Batalkan Reservasi\n");
        printf(" 6. Hapus Meja\n");
        printf(" 7. Tampilkan Reservasi per Meja\n");
        printf(" 8. Edit Nama Reservasi\n");
        printf(" 9. Hapus Semua Meja & Reservasi\n");
        printf(" 0. Keluar\n");
        printf("==============================================\n");
        pilih = bacaInt("Pilih menu: ");
        printf("\n");

        switch (pilih) {
            case 1: tambahMeja();            tekanEnter(); break;
            case 2: tambahReservasi();       tekanEnter(); break;
            case 3: tampilSemua();           tekanEnter(); break;
            case 4: cariReservasi();         tekanEnter(); break;
            case 5: batalReservasi();        tekanEnter(); break;
            case 6: hapusMeja();             tekanEnter(); break;
            case 7: tampilChildMeja();       tekanEnter(); break;
            case 8: editNama();              tekanEnter(); break;
            case 9: hapusMejaDanReservasi(); tekanEnter(); break;
            case 0: printf("Terima kasih!\n"); break;
            default: printf("Menu tidak valid!\n"); tekanEnter();
        }
    } while (pilih != 0);

    bebaskanSemua();
    return 0;
}
