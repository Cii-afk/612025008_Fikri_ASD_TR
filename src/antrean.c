#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "antrean.h"

void antreanInit(Antrean *q)
{
    q->depan = NULL;
    q->belakang = NULL;
    q->ukuran = 0;
}

int antreanKosong(const Antrean *q) { return q->depan == NULL; }

int antreanEnqueue(Antrean *q, const char *username, int idBuku)
{
    NodeAntrean *baru = (NodeAntrean *)malloc(sizeof(NodeAntrean));

    if (baru == NULL) return 0;
    strncpy(baru->username, username, MAX_USERNAME - 1);
    baru->username[MAX_USERNAME - 1] = '\0';
    baru->idBuku = idBuku;
    baru->next = NULL;
    if (q->belakang == NULL) q->depan = baru;
    else q->belakang->next = baru;
    q->belakang = baru;
    q->ukuran++;
    return 1;
}

int antreanDequeue(Antrean *q, char *username, int *idBuku)
{
    NodeAntrean *hapus;

    if (antreanKosong(q)) return 0;
    hapus = q->depan;
    strcpy(username, hapus->username);
    *idBuku = hapus->idBuku;
    q->depan = hapus->next;
    if (q->depan == NULL) q->belakang = NULL;
    free(hapus);
    q->ukuran--;
    return 1;
}

void antreanTampil(const Antrean *q)
{
    const NodeAntrean *p;
    int nomor = 1;

    if (antreanKosong(q)) {
        printf("  (antrean kosong)\n");
        return;
    }
    for (p = q->depan; p != NULL; p = p->next, nomor++) {
        printf("  %d. %s menunggu buku ID %d%s\n", nomor, p->username, p->idBuku,
               nomor == 1 ? "   <- DEPAN" : "");
    }
}

int antreanMuat(const char *namaFile, Antrean *q)
{
    FILE *berkas = fopen(namaFile, "r");
    char username[MAX_USERNAME];
    int idBuku;

    if (berkas == NULL) return 0;
    while (fscanf(berkas, "%31s %d", username, &idBuku) == 2) {
        antreanEnqueue(q, username, idBuku);
    }
    fclose(berkas);
    return q->ukuran;
}

int antreanSimpan(const char *namaFile, const Antrean *q)
{
    FILE *berkas = fopen(namaFile, "w");
    const NodeAntrean *p;

    if (berkas == NULL) return 0;
    for (p = q->depan; p != NULL; p = p->next) fprintf(berkas, "%s %d\n", p->username, p->idBuku);
    fclose(berkas);
    return 1;
}

void antreanBebaskan(Antrean *q)
{
    char username[MAX_USERNAME];
    int idBuku;
    while (antreanDequeue(q, username, &idBuku)) { /* kosongkan */ }
}
