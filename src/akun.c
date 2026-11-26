#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "akun.h"

static unsigned int fungsiHash(const char *kunci)
{
    unsigned long h = 5381;
    while (*kunci != '\0') {
        h = ((h << 5) + h) + (unsigned char)*kunci;
        kunci++;
    }
    return (unsigned int)(h % UKURAN_TABEL_HASH);
}

unsigned long hashPassword(const char *password)
{
    unsigned long h = 7919;
    while (*password != '\0') {
        h = h * 31 + (unsigned char)*password;
        password++;
    }
    return h;
}

void akunInit(TabelAkun *tabel)
{
    int i;
    for (i = 0; i < UKURAN_TABEL_HASH; i++) tabel->slot[i] = NULL;
    tabel->jumlah = 0;
    tabel->collision = 0;
}

EntriAkun *akunCari(const TabelAkun *tabel, const char *username)
{
    EntriAkun *p = tabel->slot[fungsiHash(username)];
    while (p != NULL && strcmp(p->username, username) != 0) p = p->next;
    return p;
}

int akunTambah(TabelAkun *tabel, const char *username, unsigned long hashPass)
{
    unsigned int indeks;
    EntriAkun *baru;

    if (akunCari(tabel, username) != NULL) return 0;
    baru = (EntriAkun *)malloc(sizeof(EntriAkun));
    if (baru == NULL) return 0;
    strncpy(baru->username, username, MAX_USERNAME - 1);
    baru->username[MAX_USERNAME - 1] = '\0';
    baru->hashPass = hashPass;

    indeks = fungsiHash(username);
    if (tabel->slot[indeks] != NULL) tabel->collision++;
    baru->next = tabel->slot[indeks];
    tabel->slot[indeks] = baru;
    tabel->jumlah++;
    return 1;
}

int akunLogin(const TabelAkun *tabel, const char *username, const char *password)
{
    EntriAkun *akun = akunCari(tabel, username);
    return akun != NULL && akun->hashPass == hashPassword(password);
}

int akunMuat(const char *namaFile, TabelAkun *tabel)
{
    FILE *berkas = fopen(namaFile, "r");
    char username[MAX_USERNAME];
    unsigned long hashPass;

    if (berkas == NULL) return 0;
    while (fscanf(berkas, "%31s %lu", username, &hashPass) == 2) {
        akunTambah(tabel, username, hashPass);
    }
    fclose(berkas);
    return tabel->jumlah;
}

int akunSimpan(const char *namaFile, const TabelAkun *tabel)
{
    FILE *berkas = fopen(namaFile, "w");
    int i;
    EntriAkun *p;

    if (berkas == NULL) return 0;
    for (i = 0; i < UKURAN_TABEL_HASH; i++) {
        for (p = tabel->slot[i]; p != NULL; p = p->next) {
            fprintf(berkas, "%s %lu\n", p->username, p->hashPass);
        }
    }
    fclose(berkas);
    return 1;
}

void akunTampilStatistik(const TabelAkun *tabel)
{
    int i;
    EntriAkun *p;

    printf("Akun terdaftar: %d | Collision: %d | Ukuran tabel: %d\n",
           tabel->jumlah, tabel->collision, UKURAN_TABEL_HASH);
    for (i = 0; i < UKURAN_TABEL_HASH; i++) {
        printf("  slot[%2d] ->", i);
        for (p = tabel->slot[i]; p != NULL; p = p->next) printf(" %s ->", p->username);
        printf(" NULL\n");
    }
}

void akunBebaskan(TabelAkun *tabel)
{
    int i;
    EntriAkun *p, *hapus;

    for (i = 0; i < UKURAN_TABEL_HASH; i++) {
        p = tabel->slot[i];
        while (p != NULL) {
            hapus = p;
            p = p->next;
            free(hapus);
        }
        tabel->slot[i] = NULL;
    }
    tabel->jumlah = 0;
    tabel->collision = 0;
}
