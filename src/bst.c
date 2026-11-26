#include <stdlib.h>
#include "bst.h"

static NodeBst *buatNode(const Buku *buku)
{
    NodeBst *node = (NodeBst *)malloc(sizeof(NodeBst));
    if (node == NULL) return NULL;
    node->data = *buku;
    node->kiri = NULL;
    node->kanan = NULL;
    return node;
}

NodeBst *bstInsert(NodeBst *akar, const Buku *buku, int *berhasil)
{
    if (akar == NULL) {
        NodeBst *baru = buatNode(buku);
        *berhasil = (baru != NULL);
        return baru;
    }
    if (buku->id < akar->data.id) {
        akar->kiri = bstInsert(akar->kiri, buku, berhasil);
    } else if (buku->id > akar->data.id) {
        akar->kanan = bstInsert(akar->kanan, buku, berhasil);
    } else {
        *berhasil = 0;   /* id ganda */
    }
    return akar;
}

NodeBst *bstCari(NodeBst *akar, int id)
{
    while (akar != NULL && akar->data.id != id) {
        akar = (id < akar->data.id) ? akar->kiri : akar->kanan;
    }
    return akar;
}

NodeBst *bstHapus(NodeBst *akar, int id, int *berhasil)
{
    NodeBst *pengganti, *anak;
    int dummy;

    if (akar == NULL) {
        *berhasil = 0;
        return NULL;
    }
    if (id < akar->data.id) {
        akar->kiri = bstHapus(akar->kiri, id, berhasil);
        return akar;
    }
    if (id > akar->data.id) {
        akar->kanan = bstHapus(akar->kanan, id, berhasil);
        return akar;
    }
    *berhasil = 1;
    if (akar->kiri == NULL) {
        anak = akar->kanan;
        free(akar);
        return anak;
    }
    if (akar->kanan == NULL) {
        anak = akar->kiri;
        free(akar);
        return anak;
    }
    pengganti = akar->kanan;
    while (pengganti->kiri != NULL) pengganti = pengganti->kiri;
    akar->data = pengganti->data;
    akar->kanan = bstHapus(akar->kanan, pengganti->data.id, &dummy);
    return akar;
}

void bstPreOrder(const NodeBst *akar, AksiBuku aksi, void *konteks)
{
    if (akar == NULL) return;
    aksi(&akar->data, konteks);
    bstPreOrder(akar->kiri, aksi, konteks);
    bstPreOrder(akar->kanan, aksi, konteks);
}

void bstInOrder(const NodeBst *akar, AksiBuku aksi, void *konteks)
{
    if (akar == NULL) return;
    bstInOrder(akar->kiri, aksi, konteks);
    aksi(&akar->data, konteks);
    bstInOrder(akar->kanan, aksi, konteks);
}

void bstPostOrder(const NodeBst *akar, AksiBuku aksi, void *konteks)
{
    if (akar == NULL) return;
    bstPostOrder(akar->kiri, aksi, konteks);
    bstPostOrder(akar->kanan, aksi, konteks);
    aksi(&akar->data, konteks);
}

int bstHitung(const NodeBst *akar)
{
    if (akar == NULL) return 0;
    return 1 + bstHitung(akar->kiri) + bstHitung(akar->kanan);
}

int bstTinggi(const NodeBst *akar)
{
    int kiri, kanan;
    if (akar == NULL) return 0;
    kiri = bstTinggi(akar->kiri);
    kanan = bstTinggi(akar->kanan);
    return 1 + (kiri > kanan ? kiri : kanan);
}

void bstBebaskan(NodeBst *akar)
{
    if (akar == NULL) return;
    bstBebaskan(akar->kiri);
    bstBebaskan(akar->kanan);
    free(akar);
}

typedef struct {
    Buku *larik;
    int indeks;
} IsiLarik;

static void salinKeLarik(const Buku *buku, void *konteks)
{
    IsiLarik *isi = (IsiLarik *)konteks;
    isi->larik[isi->indeks++] = *buku;
}

Buku *bstKeArray(const NodeBst *akar, int *jumlah)
{
    IsiLarik isi;

    *jumlah = bstHitung(akar);
    if (*jumlah == 0) return NULL;
    isi.larik = (Buku *)malloc((size_t)(*jumlah) * sizeof(Buku));
    if (isi.larik == NULL) {
        *jumlah = 0;
        return NULL;
    }
    isi.indeks = 0;
    bstInOrder(akar, salinKeLarik, &isi);
    return isi.larik;
}
