#ifndef SORTING_H
#define SORTING_H

#include "buku.h"

typedef enum { KRITERIA_ID = 1, KRITERIA_JUDUL, KRITERIA_TAHUN, KRITERIA_STOK } Kriteria;
typedef enum { URUT_NAIK = 1, URUT_TURUN } ArahUrut;
typedef enum { ALGO_BUBBLE = 1, ALGO_SELECTION, ALGO_INSERTION } AlgoSort;

long urutkanBuku(Buku *larik, int jumlah, AlgoSort algo, Kriteria kriteria, ArahUrut arah);

#endif
