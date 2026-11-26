#ifndef AKUN_H
#define AKUN_H

#define MAX_USERNAME       32
#define MIN_PANJANG_PASS   4
#define UKURAN_TABEL_HASH  11

typedef struct EntriAkun {
    char username[MAX_USERNAME];
    unsigned long hashPass;
    struct EntriAkun *next;
} EntriAkun;

typedef struct {
    EntriAkun *slot[UKURAN_TABEL_HASH];
    int jumlah;
    int collision;
} TabelAkun;

void          akunInit(TabelAkun *tabel);
int           akunTambah(TabelAkun *tabel, const char *username, unsigned long hashPass);
EntriAkun    *akunCari(const TabelAkun *tabel, const char *username);
int           akunLogin(const TabelAkun *tabel, const char *username, const char *password);
unsigned long hashPassword(const char *password);
int           akunMuat(const char *namaFile, TabelAkun *tabel);
int           akunSimpan(const char *namaFile, const TabelAkun *tabel);
void          akunTampilStatistik(const TabelAkun *tabel);
void          akunBebaskan(TabelAkun *tabel);

#endif
