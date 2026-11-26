#ifndef APP_H
#define APP_H

#include "akun.h"
#include "antrean.h"
#include "bst.h"
#include "graph.h"
#include "tumpukan.h"

#define FILE_AKUN    "data/akun.txt"
#define FILE_BUKU    "data/buku.txt"
#define FILE_GRAPH   "data/graph.txt"
#define FILE_ANTREAN "data/antrean.txt"

typedef struct {
    TabelAkun akun;
    NodeBst  *katalog;
    Graph     graph;
    Tumpukan  riwayat;
    Antrean   antrean;
    char      pengguna[MAX_USERNAME];
} Aplikasi;

void appInit(Aplikasi *app);
void appMuatData(Aplikasi *app);
void appSimpanData(const Aplikasi *app);
void appBebaskan(Aplikasi *app);
void jalankanAplikasi(Aplikasi *app);

#endif
