#include <stdio.h>
#include <stdlib.h>
#include "graph.h"

static int idValid(int id) { return id >= 1 && id <= MAX_ID_BUKU; }

void graphInit(Graph *g)
{
    int i;
    for (i = 0; i <= MAX_ID_BUKU; i++) g->adjList[i] = NULL;
    g->jmlEdge = 0;
}

int graphAdaSisi(const Graph *g, int u, int v)
{
    const NodeSisi *p;
    if (!idValid(u) || !idValid(v)) return 0;
    for (p = g->adjList[u]; p != NULL; p = p->next) {
        if (p->vertex == v) return 1;
    }
    return 0;
}

static int tambahKeList(NodeSisi **kepala, int vertex)
{
    NodeSisi *baru = (NodeSisi *)malloc(sizeof(NodeSisi));
    NodeSisi *p;

    if (baru == NULL) return 0;
    baru->vertex = vertex;
    baru->next = NULL;
    if (*kepala == NULL) {
        *kepala = baru;
    } else {
        p = *kepala;
        while (p->next != NULL) p = p->next;
        p->next = baru;
    }
    return 1;
}

int graphTambahSisi(Graph *g, int u, int v)
{
    if (!idValid(u) || !idValid(v) || u == v || graphAdaSisi(g, u, v)) return 0;
    if (!tambahKeList(&g->adjList[u], v)) return 0;
    if (!tambahKeList(&g->adjList[v], u)) return 0;
    g->jmlEdge++;
    return 1;
}

static int hapusDariList(NodeSisi **kepala, int vertex)
{
    NodeSisi *p = *kepala, *sebelum = NULL;

    while (p != NULL && p->vertex != vertex) {
        sebelum = p;
        p = p->next;
    }
    if (p == NULL) return 0;
    if (sebelum == NULL) *kepala = p->next;
    else sebelum->next = p->next;
    free(p);
    return 1;
}

void graphHapusVertex(Graph *g, int v)
{
    int i;
    NodeSisi *p, *hapus;

    if (!idValid(v)) return;
    for (i = 1; i <= MAX_ID_BUKU; i++) {
        if (i != v && hapusDariList(&g->adjList[i], v)) g->jmlEdge--;
    }
    p = g->adjList[v];
    while (p != NULL) {
        hapus = p;
        p = p->next;
        free(hapus);
    }
    g->adjList[v] = NULL;
}

int graphBfs(const Graph *g, int asal, int urutan[], int level[], int parent[])
{
    int antrean[MAX_ID_BUKU + 1];
    int visited[MAX_ID_BUKU + 1] = {0};
    int depan = 0, belakang = 0, jumlah = 0, i, u;
    const NodeSisi *p;

    for (i = 0; i <= MAX_ID_BUKU; i++) {
        level[i] = -1;
        parent[i] = 0;
    }
    visited[asal] = 1;
    level[asal] = 0;
    antrean[belakang++] = asal;
    while (depan < belakang) {
        u = antrean[depan++];
        urutan[jumlah++] = u;
        for (p = g->adjList[u]; p != NULL; p = p->next) {
            if (!visited[p->vertex]) {
                visited[p->vertex] = 1;
                level[p->vertex] = level[u] + 1;
                parent[p->vertex] = u;
                antrean[belakang++] = p->vertex;
            }
        }
    }
    return jumlah;
}

static void dfsRekursif(const Graph *g, int u, int visited[], int urutan[], int *jumlah)
{
    const NodeSisi *p;
    visited[u] = 1;
    urutan[(*jumlah)++] = u;
    for (p = g->adjList[u]; p != NULL; p = p->next) {
        if (!visited[p->vertex]) dfsRekursif(g, p->vertex, visited, urutan, jumlah);
    }
}

int graphDfs(const Graph *g, int asal, int urutan[])
{
    int visited[MAX_ID_BUKU + 1] = {0};
    int jumlah = 0;
    dfsRekursif(g, asal, visited, urutan, &jumlah);
    return jumlah;
}

static void cariJalur(const Graph *g, int u, int tujuan, int k, int visited[], int jalur[],
                      int *jumlah, int batas, AksiJalur aksi, void *konteks)
{
    const NodeSisi *p;

    if (*jumlah >= batas) return;
    visited[u] = 1;
    jalur[k] = u;
    if (u == tujuan) {
        (*jumlah)++;
        aksi(jalur, k + 1, konteks);
    } else {
        for (p = g->adjList[u]; p != NULL; p = p->next) {
            if (!visited[p->vertex]) {
                cariJalur(g, p->vertex, tujuan, k + 1, visited, jalur, jumlah, batas, aksi, konteks);
            }
        }
    }
    visited[u] = 0;
}

int graphSemuaJalur(const Graph *g, int asal, int tujuan, int batas, AksiJalur aksi, void *konteks)
{
    int visited[MAX_ID_BUKU + 1] = {0};
    int jalur[MAX_ID_BUKU + 1];
    int jumlah = 0;

    cariJalur(g, asal, tujuan, 0, visited, jalur, &jumlah, batas, aksi, konteks);
    return jumlah;
}

int graphMuat(const char *namaFile, Graph *g)
{
    FILE *berkas = fopen(namaFile, "r");
    int jmlEdge, i, u, v;

    if (berkas == NULL) return 0;
    if (fscanf(berkas, "%d", &jmlEdge) != 1) {
        fclose(berkas);
        return 0;
    }
    for (i = 0; i < jmlEdge; i++) {
        if (fscanf(berkas, "%d %d", &u, &v) != 2) break;
        graphTambahSisi(g, u, v);
    }
    fclose(berkas);
    return g->jmlEdge;
}

int graphSimpan(const char *namaFile, const Graph *g)
{
    FILE *berkas = fopen(namaFile, "w");
    int u;
    const NodeSisi *p;

    if (berkas == NULL) return 0;
    fprintf(berkas, "%d\n", g->jmlEdge);
    for (u = 1; u <= MAX_ID_BUKU; u++) {
        for (p = g->adjList[u]; p != NULL; p = p->next) {
            if (u < p->vertex) fprintf(berkas, "%d %d\n", u, p->vertex);
        }
    }
    fclose(berkas);
    return 1;
}

void graphBebaskan(Graph *g)
{
    int i;
    NodeSisi *p, *hapus;

    for (i = 0; i <= MAX_ID_BUKU; i++) {
        p = g->adjList[i];
        while (p != NULL) {
            hapus = p;
            p = p->next;
            free(hapus);
        }
        g->adjList[i] = NULL;
    }
    g->jmlEdge = 0;
}
