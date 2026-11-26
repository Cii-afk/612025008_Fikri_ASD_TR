#include "sorting.h"
#include "util.h"

static int bandingkan(const Buku *a, const Buku *b, Kriteria kriteria)
{
    switch (kriteria) {
    case KRITERIA_ID:    return a->id - b->id;
    case KRITERIA_JUDUL: return bandingTeksAbaikanKapital(a->judul, b->judul);
    case KRITERIA_TAHUN: return a->tahun - b->tahun;
    case KRITERIA_STOK:  return a->stok - b->stok;
    }
    return 0;
}

static int harusSetelah(const Buku *a, const Buku *b, Kriteria kriteria, ArahUrut arah, long *banding)
{
    int hasil = bandingkan(a, b, kriteria);
    (*banding)++;
    return (arah == URUT_NAIK) ? hasil > 0 : hasil < 0;
}

static void tukar(Buku *a, Buku *b)
{
    Buku sementara = *a;
    *a = *b;
    *b = sementara;
}

static long bubbleSort(Buku *larik, int n, Kriteria k, ArahUrut arah)
{
    long banding = 0;
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (harusSetelah(&larik[j], &larik[j + 1], k, arah, &banding)) tukar(&larik[j], &larik[j + 1]);
        }
    }
    return banding;
}

static long selectionSort(Buku *larik, int n, Kriteria k, ArahUrut arah)
{
    long banding = 0;
    int i, j, terpilih;
    for (i = 0; i < n - 1; i++) {
        terpilih = i;
        for (j = i + 1; j < n; j++) {
            if (harusSetelah(&larik[terpilih], &larik[j], k, arah, &banding)) terpilih = j;
        }
        if (terpilih != i) tukar(&larik[i], &larik[terpilih]);
    }
    return banding;
}

static long insertionSort(Buku *larik, int n, Kriteria k, ArahUrut arah)
{
    long banding = 0;
    int i, j;
    Buku kunci;
    for (i = 1; i < n; i++) {
        kunci = larik[i];
        j = i - 1;
        while (j >= 0 && harusSetelah(&larik[j], &kunci, k, arah, &banding)) {
            larik[j + 1] = larik[j];
            j--;
        }
        larik[j + 1] = kunci;
    }
    return banding;
}

long urutkanBuku(Buku *larik, int jumlah, AlgoSort algo, Kriteria kriteria, ArahUrut arah)
{
    switch (algo) {
    case ALGO_BUBBLE:    return bubbleSort(larik, jumlah, kriteria, arah);
    case ALGO_SELECTION: return selectionSort(larik, jumlah, kriteria, arah);
    case ALGO_INSERTION: return insertionSort(larik, jumlah, kriteria, arah);
    }
    return 0;
}
