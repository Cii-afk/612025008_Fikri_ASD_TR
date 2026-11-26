#ifndef BUKU_H
#define BUKU_H

#define MAX_JUDUL      60
#define MAX_PENGARANG  40
#define MAX_ID_BUKU    100
#define MAX_TOTAL_STOK 99
#define TAHUN_MIN      1000
#define TAHUN_MAX      2100

typedef struct {
    int  id;
    char judul[MAX_JUDUL];
    char pengarang[MAX_PENGARANG];
    int  tahun;
    int  stok;
    int  total;
} Buku;

#endif
