#ifndef BST_H
#define BST_H

#include "buku.h"

typedef struct NodeBst {
    Buku data;
    struct NodeBst *kiri;
    struct NodeBst *kanan;
} NodeBst;

typedef void (*AksiBuku)(const Buku *buku, void *konteks);

NodeBst *bstInsert(NodeBst *akar, const Buku *buku, int *berhasil);
NodeBst *bstCari(NodeBst *akar, int id);
NodeBst *bstHapus(NodeBst *akar, int id, int *berhasil);
void     bstPreOrder(const NodeBst *akar, AksiBuku aksi, void *konteks);
void     bstInOrder(const NodeBst *akar, AksiBuku aksi, void *konteks);
void     bstPostOrder(const NodeBst *akar, AksiBuku aksi, void *konteks);
int      bstHitung(const NodeBst *akar);
int      bstTinggi(const NodeBst *akar);
void     bstBebaskan(NodeBst *akar);
Buku    *bstKeArray(const NodeBst *akar, int *jumlah);

#endif
