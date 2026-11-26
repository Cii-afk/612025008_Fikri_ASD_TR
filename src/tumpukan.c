#include <stdio.h>
#include <stdlib.h>
#include "tumpukan.h"

void tumpukanInit(Tumpukan *s)
{
    s->top = NULL;
    s->ukuran = 0;
}

int tumpukanKosong(const Tumpukan *s) { return s->top == NULL; }

int tumpukanPenuh(const Tumpukan *s) { return s->ukuran >= MAKS_RIWAYAT; }

int tumpukanPush(Tumpukan *s, JenisAksi jenis, const Buku *buku)
{
    NodeAksi *baru;

    if (tumpukanPenuh(s)) return 0;
    baru = (NodeAksi *)malloc(sizeof(NodeAksi));
    if (baru == NULL) return 0;
    baru->jenis = jenis;
    baru->buku = *buku;
    baru->next = s->top;
    s->top = baru;
    s->ukuran++;
    return 1;
}

int tumpukanPop(Tumpukan *s, JenisAksi *jenis, Buku *buku)
{
    NodeAksi *bantu;

    if (tumpukanKosong(s)) return 0;
    bantu = s->top;
    *jenis = bantu->jenis;
    *buku = bantu->buku;
    s->top = bantu->next;
    free(bantu);
    s->ukuran--;
    return 1;
}

const char *namaAksi(JenisAksi jenis)
{
    switch (jenis) {
    case AKSI_TAMBAH:  return "Tambah buku";
    case AKSI_HAPUS:   return "Hapus buku";
    case AKSI_PINJAM:  return "Pinjam buku";
    case AKSI_KEMBALI: return "Kembalikan buku";
    }
    return "?";
}

void tumpukanTampil(const Tumpukan *s)
{
    const NodeAksi *p;
    int nomor = 1;

    if (tumpukanKosong(s)) {
        printf("  (riwayat kosong)\n");
        return;
    }
    for (p = s->top; p != NULL; p = p->next, nomor++) {
        printf("  %d. %-16s [%d] %s%s\n", nomor, namaAksi(p->jenis), p->buku.id,
               p->buku.judul, nomor == 1 ? "   <- TOP (aksi terakhir)" : "");
    }
}

void tumpukanBebaskan(Tumpukan *s)
{
    JenisAksi jenis;
    Buku buku;
    while (tumpukanPop(s, &jenis, &buku)) { /* kosongkan */ }
}
