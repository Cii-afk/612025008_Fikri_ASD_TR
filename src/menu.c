#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "app.h"
#include "katalog.h"
#include "searching.h"
#include "sorting.h"
#include "util.h"

#define BATAS_JALUR 20


static const char *judulBuku(const Aplikasi *app, int id)
{
    NodeBst *node = bstCari(app->katalog, id);
    return node != NULL ? node->data.judul : "(tidak ada)";
}

static int bacaIdAda(const Aplikasi *app, const char *prompt, int *id)
{
    if (!bacaInt(prompt, 1, MAX_ID_BUKU, id)) return 0;
    if (bstCari(app->katalog, *id) == NULL) {
        printf("  [!] Buku dengan ID %d tidak ditemukan.\n", *id);
        return 0;
    }
    return 1;
}

static int bacaTeksBuku(const char *prompt, char *tujuan, size_t ukuran)
{
    char buffer[MAX_INPUT];

    for (;;) {
        if (!bacaBaris(prompt, buffer, sizeof buffer)) return 0;
        if (buffer[0] == '\0' || strchr(buffer, '|') != NULL || strlen(buffer) >= ukuran) {
            printf("  [!] Tidak boleh kosong, tanpa '|', maksimal %d karakter.\n", (int)ukuran - 1);
            continue;
        }
        strcpy(tujuan, buffer);
        return 1;
    }
}

static void catatAksi(Aplikasi *app, JenisAksi jenis, const Buku *buku)
{
    if (!tumpukanPush(&app->riwayat, jenis, buku)) {
        printf("  [i] Riwayat penuh, aksi ini tidak bisa di-undo.\n");
    }
    appSimpanData(app);
}


static void aksiRegister(Aplikasi *app)
{
    char username[MAX_INPUT], password[MAX_INPUT];

    printf("\n== REGISTER ==\n");
    if (!bacaBaris("Username : ", username, sizeof username)) return;
    if (!bacaBaris("Password : ", password, sizeof password)) return;
    if (username[0] == '\0' || password[0] == '\0') {
        printf("  [!] Username dan password tidak boleh kosong.\n");
    } else if (!tanpaSpasi(username) || !tanpaSpasi(password)) {
        printf("  [!] Username dan password tidak boleh mengandung spasi.\n");
    } else if (strlen(username) >= MAX_USERNAME || strlen(password) >= MAX_USERNAME) {
        printf("  [!] Maksimal %d karakter.\n", MAX_USERNAME - 1);
    } else if (strlen(password) < MIN_PANJANG_PASS) {
        printf("  [!] Password minimal %d karakter.\n", MIN_PANJANG_PASS);
    } else if (!akunTambah(&app->akun, username, hashPassword(password))) {
        printf("  [!] Username sudah digunakan.\n");
    } else {
        akunSimpan(FILE_AKUN, &app->akun);
        printf("  [OK] Registrasi berhasil. Silakan login.\n");
    }
}

static int aksiLogin(Aplikasi *app)
{
    char username[MAX_INPUT], password[MAX_INPUT];

    printf("\n== LOGIN ==\n");
    if (!bacaBaris("Username : ", username, sizeof username)) return 0;
    if (!bacaBaris("Password : ", password, sizeof password)) return 0;
    if (username[0] == '\0' || password[0] == '\0') {
        printf("  [!] Username dan password tidak boleh kosong.\n");
        return 0;
    }
    if (!akunLogin(&app->akun, username, password)) {
        printf("  [!] Login gagal: username atau password salah.\n");
        return 0;
    }
    strcpy(app->pengguna, username);
    printf("  [OK] Selamat datang, %s!\n", app->pengguna);
    return 1;
}


static void aksiTambahBuku(Aplikasi *app)
{
    Buku buku;
    int ok = 0;

    if (!bacaInt("ID buku (1-100)  : ", 1, MAX_ID_BUKU, &buku.id)) return;
    if (bstCari(app->katalog, buku.id) != NULL) {
        printf("  [!] ID %d sudah dipakai.\n", buku.id);
        return;
    }
    if (!bacaTeksBuku("Judul            : ", buku.judul, MAX_JUDUL)) return;
    if (!bacaTeksBuku("Pengarang        : ", buku.pengarang, MAX_PENGARANG)) return;
    if (!bacaInt("Tahun terbit      : ", TAHUN_MIN, TAHUN_MAX, &buku.tahun)) return;
    if (!bacaInt("Jumlah eksemplar  : ", 1, MAX_TOTAL_STOK, &buku.total)) return;
    buku.stok = buku.total;
    app->katalog = bstInsert(app->katalog, &buku, &ok);
    if (!ok) {
        printf("  [!] Gagal menambah buku.\n");
        return;
    }
    catatAksi(app, AKSI_TAMBAH, &buku);
    printf("  [OK] Buku \"%s\" ditambahkan.\n", buku.judul);
}

static void aksiHapusBuku(Aplikasi *app)
{
    int id, ok = 0;
    Buku salinan;

    if (!bacaIdAda(app, "ID buku yang dihapus : ", &id)) return;
    salinan = bstCari(app->katalog, id)->data;
    if (!bacaYaTidak("Yakin hapus? (y/t) : ")) return;
    app->katalog = bstHapus(app->katalog, id, &ok);
    graphHapusVertex(&app->graph, id);
    catatAksi(app, AKSI_HAPUS, &salinan);
    printf("  [OK] Buku \"%s\" dihapus (relasinya ikut dihapus).\n", salinan.judul);
}

static void aksiLihatKatalog(const Aplikasi *app)
{
    int pilihan;

    if (app->katalog == NULL) {
        printf("  Katalog kosong.\n");
        return;
    }
    printf("1. In-order (urut ID)\n2. Pre-order\n3. Post-order\n");
    if (!bacaInt("Jenis traversal : ", 1, 3, &pilihan)) return;
    printf("\n");
    cetakHeaderBuku();
    if (pilihan == 1) bstInOrder(app->katalog, cetakBukuCb, NULL);
    else if (pilihan == 2) bstPreOrder(app->katalog, cetakBukuCb, NULL);
    else bstPostOrder(app->katalog, cetakBukuCb, NULL);
    printf("\nJumlah buku: %d | Tinggi BST: %d\n", bstHitung(app->katalog), bstTinggi(app->katalog));
}

static void menuKatalog(Aplikasi *app)
{
    int pilihan;

    for (;;) {
        printf("\n-- KATALOG BUKU --\n1. Tambah buku\n2. Hapus buku\n3. Lihat katalog (traversal)\n0. Kembali\n");
        if (!bacaInt("Pilihan : ", 0, 3, &pilihan) || pilihan == 0) return;
        if (pilihan == 1) aksiTambahBuku(app);
        else if (pilihan == 2) aksiHapusBuku(app);
        else aksiLihatKatalog(app);
    }
}


static void aksiUrutkan(const Aplikasi *app)
{
    int jumlah, kriteria, arah, algo, i;
    long banding;
    Buku *larik = bstKeArray(app->katalog, &jumlah);

    if (larik == NULL) {
        printf("  Katalog kosong.\n");
        return;
    }
    printf("Kriteria : 1.ID  2.Judul  3.Tahun  4.Stok\n");
    if (!bacaInt("Pilih kriteria : ", 1, 4, &kriteria)) { free(larik); return; }
    printf("Arah     : 1.Ascending  2.Descending\n");
    if (!bacaInt("Pilih arah     : ", 1, 2, &arah)) { free(larik); return; }
    printf("Algoritma: 1.Bubble  2.Selection  3.Insertion\n");
    if (!bacaInt("Pilih algoritma: ", 1, 3, &algo)) { free(larik); return; }

    banding = urutkanBuku(larik, jumlah, (AlgoSort)algo, (Kriteria)kriteria, (ArahUrut)arah);
    printf("\n");
    cetakHeaderBuku();
    for (i = 0; i < jumlah; i++) cetakBuku(&larik[i]);
    printf("\nJumlah perbandingan: %ld\n", banding);
    free(larik);
}

static void aksiCari(const Aplikasi *app)
{
    int jumlah, pilihan, id, indeks, i, ditemukan;
    char kata[MAX_INPUT];
    int *hasil;
    Buku *larik = bstKeArray(app->katalog, &jumlah);
    NodeBst *node;

    if (larik == NULL) {
        printf("  Katalog kosong.\n");
        return;
    }
    printf("1. Sequential search (judul)\n2. Binary search (ID, larik terurut)\n3. Search di BST (ID)\n");
    if (!bacaInt("Metode : ", 1, 3, &pilihan)) { free(larik); return; }

    if (pilihan == 1) {
        hasil = (int *)malloc((size_t)jumlah * sizeof(int));
        if (hasil != NULL && bacaBaris("Kata kunci judul : ", kata, sizeof kata)) {
            ditemukan = cariSekuensialJudul(larik, jumlah, kata, hasil);
            if (ditemukan == 0 || kata[0] == '\0') {
                printf("  Buku dengan judul tersebut tidak ditemukan.\n");
            } else {
                cetakHeaderBuku();
                for (i = 0; i < ditemukan; i++) cetakBuku(&larik[hasil[i]]);
            }
        }
        free(hasil);
    } else if (bacaInt("ID buku : ", 1, MAX_ID_BUKU, &id)) {
        if (pilihan == 2) {
            indeks = cariBinerId(larik, jumlah, id);
            if (indeks < 0) {
                printf("  Buku ID %d tidak ditemukan.\n", id);
            } else {
                printf("  Ditemukan pada indeks larik ke-%d:\n", indeks);
                cetakHeaderBuku();
                cetakBuku(&larik[indeks]);
            }
        } else {
            node = bstCari(app->katalog, id);
            if (node == NULL) {
                printf("  Buku ID %d tidak ditemukan.\n", id);
            } else {
                cetakHeaderBuku();
                cetakBuku(&node->data);
            }
        }
    }
    free(larik);
}

static void aksiPinjam(Aplikasi *app)
{
    int id;
    NodeBst *node;

    if (!bacaIdAda(app, "ID buku yang dipinjam : ", &id)) return;
    node = bstCari(app->katalog, id);
    if (node->data.stok > 0) {
        node->data.stok--;
        catatAksi(app, AKSI_PINJAM, &node->data);
        printf("  [OK] \"%s\" dipinjam. Sisa stok: %d\n", node->data.judul, node->data.stok);
    } else {
        printf("  Stok \"%s\" habis.\n", node->data.judul);
        if (bacaYaTidak("Masuk antrean? (y/t) : ")) {
            antreanEnqueue(&app->antrean, app->pengguna, id);
            appSimpanData(app);
            printf("  [OK] Anda masuk antrean urutan ke-%d.\n", app->antrean.ukuran);
        }
    }
}

static void aksiKembalikan(Aplikasi *app)
{
    int id;
    NodeBst *node;

    if (!bacaIdAda(app, "ID buku yang dikembalikan : ", &id)) return;
    node = bstCari(app->katalog, id);
    if (node->data.stok >= node->data.total) {
        printf("  [!] Semua eksemplar sudah ada di perpustakaan.\n");
        return;
    }
    node->data.stok++;
    catatAksi(app, AKSI_KEMBALI, &node->data);
    printf("  [OK] \"%s\" dikembalikan. Stok: %d\n", node->data.judul, node->data.stok);
}

static void aksiLayaniAntrean(Aplikasi *app)
{
    char username[MAX_USERNAME];
    int id;
    NodeBst *node;

    if (!antreanDequeue(&app->antrean, username, &id)) {
        printf("  Antrean kosong.\n");
        return;
    }
    node = bstCari(app->katalog, id);
    if (node == NULL) {
        printf("  Buku ID %d sudah tidak ada, %s dikeluarkan dari antrean.\n", id, username);
    } else if (node->data.stok > 0) {
        node->data.stok--;
        catatAksi(app, AKSI_PINJAM, &node->data);
        printf("  [OK] %s berhasil meminjam \"%s\".\n", username, node->data.judul);
    } else {
        antreanEnqueue(&app->antrean, username, id);
        printf("  Stok \"%s\" masih habis, %s kembali ke belakang antrean.\n", node->data.judul, username);
    }
    appSimpanData(app);
}

static void menuPeminjaman(Aplikasi *app)
{
    int pilihan;

    for (;;) {
        printf("\n-- PEMINJAMAN --\n1. Pinjam buku\n2. Kembalikan buku\n3. Layani antrean (dequeue)\n4. Lihat antrean\n0. Kembali\n");
        if (!bacaInt("Pilihan : ", 0, 4, &pilihan) || pilihan == 0) return;
        if (pilihan == 1) aksiPinjam(app);
        else if (pilihan == 2) aksiKembalikan(app);
        else if (pilihan == 3) aksiLayaniAntrean(app);
        else antreanTampil(&app->antrean);
    }
}

static void aksiUndo(Aplikasi *app)
{
    JenisAksi jenis;
    Buku buku;
    NodeBst *node;
    int ok = 0;

    if (!tumpukanPop(&app->riwayat, &jenis, &buku)) {
        printf("  Tidak ada aksi yang dapat dibatalkan.\n");
        return;
    }
    switch (jenis) {
    case AKSI_TAMBAH:
        app->katalog = bstHapus(app->katalog, buku.id, &ok);
        graphHapusVertex(&app->graph, buku.id);
        break;
    case AKSI_HAPUS:
        app->katalog = bstInsert(app->katalog, &buku, &ok);
        break;
    case AKSI_PINJAM:
        node = bstCari(app->katalog, buku.id);
        if (node != NULL && node->data.stok < node->data.total) node->data.stok++;
        break;
    case AKSI_KEMBALI:
        node = bstCari(app->katalog, buku.id);
        if (node != NULL && node->data.stok > 0) node->data.stok--;
        break;
    }
    appSimpanData(app);
    printf("  [OK] Undo \"%s\" untuk buku [%d] %s.\n", namaAksi(jenis), buku.id, buku.judul);
}

static void menuRiwayat(Aplikasi *app)
{
    printf("\n-- RIWAYAT AKSI (STACK, LIFO) --\n");
    tumpukanTampil(&app->riwayat);
    if (!tumpukanKosong(&app->riwayat) && bacaYaTidak("Undo aksi terakhir? (y/t) : ")) {
        aksiUndo(app);
    }
}

static void aksiTambahRelasi(Aplikasi *app)
{
    int u, v;

    if (!bacaIdAda(app, "ID buku pertama : ", &u)) return;
    if (!bacaIdAda(app, "ID buku kedua   : ", &v)) return;
    if (u == v) printf("  [!] Buku tidak bisa berelasi dengan dirinya sendiri.\n");
    else if (!graphTambahSisi(&app->graph, u, v)) printf("  [!] Relasi sudah ada.\n");
    else {
        appSimpanData(app);
        printf("  [OK] \"%s\" <-> \"%s\"\n", judulBuku(app, u), judulBuku(app, v));
    }
}

static void aksiTampilRelasi(const Aplikasi *app)
{
    int u;
    const NodeSisi *p;

    printf("\nAdjacency list (%d relasi):\n", app->graph.jmlEdge);
    for (u = 1; u <= MAX_ID_BUKU; u++) {
        if (bstCari(app->katalog, u) == NULL) continue;
        printf("  [%d] %s ->", u, judulBuku(app, u));
        for (p = app->graph.adjList[u]; p != NULL; p = p->next) printf(" %d ->", p->vertex);
        printf(" NULL\n");
    }
}

static void aksiBfs(const Aplikasi *app)
{
    int asal, urutan[MAX_ID_BUKU + 1], level[MAX_ID_BUKU + 1], parent[MAX_ID_BUKU + 1];
    int n, i, lv, maks = 0;

    if (!bacaIdAda(app, "ID buku asal : ", &asal)) return;
    n = graphBfs(&app->graph, asal, urutan, level, parent);
    printf("\nRekomendasi dari \"%s\" (BFS, per level):\n", judulBuku(app, asal));
    if (n <= 1) {
        printf("  Buku ini belum punya relasi.\n");
        return;
    }
    for (i = 1; i < n; i++) {
        if (level[urutan[i]] > maks) maks = level[urutan[i]];
    }
    for (lv = 1; lv <= maks; lv++) {
        printf(" Level %d (%s):\n", lv, lv == 1 ? "terkait langsung" : "terkait tidak langsung");
        for (i = 1; i < n; i++) {
            if (level[urutan[i]] == lv) printf("   - [%d] %s\n", urutan[i], judulBuku(app, urutan[i]));
        }
    }
}

static void aksiDfs(const Aplikasi *app)
{
    int asal, urutan[MAX_ID_BUKU + 1], n, i;

    if (!bacaIdAda(app, "ID buku asal : ", &asal)) return;
    n = graphDfs(&app->graph, asal, urutan);
    printf("\nJelajah tema dari \"%s\" (DFS):\n", judulBuku(app, asal));
    for (i = 0; i < n; i++) printf("  %d. [%d] %s\n", i + 1, urutan[i], judulBuku(app, urutan[i]));
    printf("  Total %d buku terjangkau.\n", n);
}

static void aksiJalurTerpendek(const Aplikasi *app)
{
    int asal, tujuan, urutan[MAX_ID_BUKU + 1], level[MAX_ID_BUKU + 1], parent[MAX_ID_BUKU + 1];
    int jalur[MAX_ID_BUKU + 1], panjang = 0, v, i;

    if (!bacaIdAda(app, "ID buku asal   : ", &asal)) return;
    if (!bacaIdAda(app, "ID buku tujuan : ", &tujuan)) return;
    graphBfs(&app->graph, asal, urutan, level, parent);
    if (level[tujuan] == -1) {
        printf("  Kedua buku tidak terhubung oleh relasi apa pun.\n");
        return;
    }
    for (v = tujuan; v != 0; v = parent[v]) jalur[panjang++] = v;
    printf("  Jalur terpendek (%d relasi): ", level[tujuan]);
    for (i = panjang - 1; i >= 0; i--) printf("[%d] %s%s", jalur[i], judulBuku(app, jalur[i]), i > 0 ? " -> " : "\n");
}

static void cetakJalurCb(const int *jalur, int panjang, void *konteks)
{
    const Aplikasi *app = (const Aplikasi *)konteks;
    int i;

    printf("  ");
    for (i = 0; i < panjang; i++) printf("[%d] %s%s", jalur[i], judulBuku(app, jalur[i]), i < panjang - 1 ? " -> " : "");
    printf(" (%d relasi)\n", panjang - 1);
}

static void aksiSemuaJalur(const Aplikasi *app)
{
    int asal, tujuan, jumlah;

    if (!bacaIdAda(app, "ID buku asal   : ", &asal)) return;
    if (!bacaIdAda(app, "ID buku tujuan : ", &tujuan)) return;
    printf("\nSemua jalur (DFS backtracking, maks %d):\n", BATAS_JALUR);
    jumlah = graphSemuaJalur(&app->graph, asal, tujuan, BATAS_JALUR, cetakJalurCb, (void *)app);
    if (jumlah == 0) printf("  Tidak ada jalur.\n");
    else printf("Total ditampilkan: %d jalur\n", jumlah);
}

static void menuRelasi(Aplikasi *app)
{
    int pilihan;

    for (;;) {
        printf("\n-- RELASI BUKU (GRAPH) --\n1. Tambah relasi\n2. Lihat adjacency list\n"
               "3. Rekomendasi (BFS)\n4. Jelajah tema (DFS)\n5. Jalur terpendek (BFS)\n"
               "6. Semua jalur (DFS backtracking)\n0. Kembali\n");
        if (!bacaInt("Pilihan : ", 0, 6, &pilihan) || pilihan == 0) return;
        switch (pilihan) {
        case 1: aksiTambahRelasi(app); break;
        case 2: aksiTampilRelasi(app); break;
        case 3: aksiBfs(app); break;
        case 4: aksiDfs(app); break;
        case 5: aksiJalurTerpendek(app); break;
        default: aksiSemuaJalur(app); break;
        }
    }
}

static int menuUtama(Aplikasi *app)
{
    int pilihan;

    for (;;) {
        printf("\n==== PUSTAKAKU | Pengguna: %s ====\n", app->pengguna);
        printf("1. Katalog buku (BST)\n2. Urutkan katalog (sorting)\n3. Cari buku (searching)\n"
               "4. Peminjaman & antrean (queue)\n5. Riwayat & undo (stack)\n"
               "6. Relasi buku (graph BFS/DFS)\n7. Info tabel hash akun\n0. Logout\n");
        if (!bacaInt("Pilihan : ", 0, 7, &pilihan)) return 0;
        switch (pilihan) {
        case 0:
            appSimpanData(app);
            app->pengguna[0] = '\0';
            printf("  [OK] Logout berhasil.\n");
            return 1;
        case 1: menuKatalog(app); break;
        case 2: aksiUrutkan(app); tungguEnter(); break;
        case 3: aksiCari(app); tungguEnter(); break;
        case 4: menuPeminjaman(app); break;
        case 5: menuRiwayat(app); break;
        case 6: menuRelasi(app); break;
        default: akunTampilStatistik(&app->akun); tungguEnter(); break;
        }
    }
}

void jalankanAplikasi(Aplikasi *app)
{
    int pilihan;

    for (;;) {
        printf("\n==== PUSTAKAKU - Sistem Manajemen Perpustakaan Mini ====\n");
        printf("1. Register\n2. Login\n0. Keluar\n");
        if (!bacaInt("Pilihan : ", 0, 2, &pilihan) || pilihan == 0) return;
        if (pilihan == 1) {
            aksiRegister(app);
        } else if (aksiLogin(app)) {
            if (!menuUtama(app)) return;
        }
    }
}
