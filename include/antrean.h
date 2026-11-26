#ifndef ANTREAN_H
#define ANTREAN_H

#include "akun.h"

typedef struct NodeAntrean {
    char username[MAX_USERNAME];
    int idBuku;
    struct NodeAntrean *next;
} NodeAntrean;

typedef struct {
    NodeAntrean *depan;
    NodeAntrean *belakang;
    int ukuran;
} Antrean;

void antreanInit(Antrean *q);
int  antreanKosong(const Antrean *q);
int  antreanEnqueue(Antrean *q, const char *username, int idBuku);
int  antreanDequeue(Antrean *q, char *username, int *idBuku);
void antreanTampil(const Antrean *q);
int  antreanMuat(const char *namaFile, Antrean *q);
int  antreanSimpan(const char *namaFile, const Antrean *q);
void antreanBebaskan(Antrean *q);

#endif
