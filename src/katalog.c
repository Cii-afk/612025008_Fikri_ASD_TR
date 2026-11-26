#include <stdio.h>
#include <string.h>
#include "katalog.h"
#include "util.h"

#define FORMAT_BARIS_BUKU "%d|%59[^|]|%39[^|]|%d|%d|%d"

int katalogMuat(const char *namaFile, NodeBst **akar)
{
    FILE *berkas = fopen(namaFile, "r");
    char baris[MAX_INPUT * 2];
    int jumlah = 0;

    if (berkas == NULL) return 0;
    while (fgets(baris, (int)sizeof baris, berkas) != NULL) {
        Buku buku;
        int ok = 0;

        if (sscanf(baris, FORMAT_BARIS_BUKU, &buku.id, buku.judul, buku.pengarang,
                   &buku.tahun, &buku.stok, &buku.total) != 6) continue;
        if (buku.id < 1 || buku.id > MAX_ID_BUKU || buku.total < 1 ||
            buku.stok < 0 || buku.stok > buku.total) continue;
        *akar = bstInsert(*akar, &buku, &ok);
        if (ok) jumlah++;
    }
    fclose(berkas);
    return jumlah;
}

static void tulisBuku(const Buku *buku, void *konteks)
{
    fprintf((FILE *)konteks, "%d|%s|%s|%d|%d|%d\n", buku->id, buku->judul,
            buku->pengarang, buku->tahun, buku->stok, buku->total);
}

int katalogSimpan(const char *namaFile, const NodeBst *akar)
{
    FILE *berkas = fopen(namaFile, "w");

    if (berkas == NULL) return 0;
    bstPreOrder(akar, tulisBuku, berkas);
    fclose(berkas);
    return 1;
}

void cetakHeaderBuku(void)
{
    printf("%-4s %-30s %-22s %-5s %s\n", "ID", "Judul", "Pengarang", "Tahun", "Stok");
    printf("---- ------------------------------ ---------------------- ----- ------\n");
}

void cetakBuku(const Buku *buku)
{
    printf("%-4d %-30.30s %-22.22s %-5d %d/%d\n", buku->id, buku->judul,
           buku->pengarang, buku->tahun, buku->stok, buku->total);
}

void cetakBukuCb(const Buku *buku, void *konteks)
{
    (void)konteks;
    cetakBuku(buku);
}
