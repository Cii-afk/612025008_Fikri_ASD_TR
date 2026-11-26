#ifndef KATALOG_H
#define KATALOG_H

#include "bst.h"

int  katalogMuat(const char *namaFile, NodeBst **akar);
int  katalogSimpan(const char *namaFile, const NodeBst *akar);
void cetakHeaderBuku(void);
void cetakBuku(const Buku *buku);
void cetakBukuCb(const Buku *buku, void *konteks);

#endif
