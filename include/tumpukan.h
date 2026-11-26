#ifndef TUMPUKAN_H
#define TUMPUKAN_H

#include "buku.h"

#define MAKS_RIWAYAT 100

typedef enum { AKSI_TAMBAH, AKSI_HAPUS, AKSI_PINJAM, AKSI_KEMBALI } JenisAksi;

typedef struct NodeAksi {
    JenisAksi jenis;
    Buku buku;
    struct NodeAksi *next;
} NodeAksi;

typedef struct {
    NodeAksi *top;
    int ukuran;
} Tumpukan;

void        tumpukanInit(Tumpukan *s);
int         tumpukanKosong(const Tumpukan *s);
int         tumpukanPenuh(const Tumpukan *s);
int         tumpukanPush(Tumpukan *s, JenisAksi jenis, const Buku *buku);
int         tumpukanPop(Tumpukan *s, JenisAksi *jenis, Buku *buku);
const char *namaAksi(JenisAksi jenis);
void        tumpukanTampil(const Tumpukan *s);
void        tumpukanBebaskan(Tumpukan *s);

#endif
