#include "searching.h"
#include "util.h"

int cariSekuensialJudul(const Buku *larik, int jumlah, const char *kata, int hasil[])
{
    int i, ditemukan = 0;
    for (i = 0; i < jumlah; i++) {
        if (mengandungTeks(larik[i].judul, kata)) hasil[ditemukan++] = i;
    }
    return ditemukan;
}

int cariBinerId(const Buku *larik, int jumlah, int id)
{
    int kiri = 0, kanan = jumlah - 1, tengah;

    while (kiri <= kanan) {
        tengah = kiri + (kanan - kiri) / 2;
        if (larik[tengah].id == id) return tengah;
        if (larik[tengah].id < id) kiri = tengah + 1;
        else kanan = tengah - 1;
    }
    return -1;
}
