#ifndef SEARCHING_H
#define SEARCHING_H

#include "buku.h"

int cariSekuensialJudul(const Buku *larik, int jumlah, const char *kata, int hasil[]);

int cariBinerId(const Buku *larik, int jumlah, int id);

#endif
