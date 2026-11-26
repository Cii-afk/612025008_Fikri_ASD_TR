#include <stdio.h>
#include "app.h"
#include "katalog.h"

void appInit(Aplikasi *app)
{
    akunInit(&app->akun);
    app->katalog = NULL;
    graphInit(&app->graph);
    tumpukanInit(&app->riwayat);
    antreanInit(&app->antrean);
    app->pengguna[0] = '\0';
}

void appMuatData(Aplikasi *app)
{
    akunMuat(FILE_AKUN, &app->akun);
    katalogMuat(FILE_BUKU, &app->katalog);
    graphMuat(FILE_GRAPH, &app->graph);
    antreanMuat(FILE_ANTREAN, &app->antrean);
}

void appSimpanData(const Aplikasi *app)
{
    if (!akunSimpan(FILE_AKUN, &app->akun) || !katalogSimpan(FILE_BUKU, app->katalog) ||
        !graphSimpan(FILE_GRAPH, &app->graph) || !antreanSimpan(FILE_ANTREAN, &app->antrean)) {
        printf("  [!] Peringatan: sebagian data gagal disimpan (jalankan dari folder utama repo).\n");
    }
}

void appBebaskan(Aplikasi *app)
{
    akunBebaskan(&app->akun);
    bstBebaskan(app->katalog);
    app->katalog = NULL;
    graphBebaskan(&app->graph);
    tumpukanBebaskan(&app->riwayat);
    antreanBebaskan(&app->antrean);
}
