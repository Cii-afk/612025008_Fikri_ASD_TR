#ifndef GRAPH_H
#define GRAPH_H

#include "buku.h"

typedef struct NodeSisi {
    int vertex;
    struct NodeSisi *next;
} NodeSisi;

typedef struct {
    NodeSisi *adjList[MAX_ID_BUKU + 1];
    int jmlEdge;
} Graph;

typedef void (*AksiJalur)(const int *jalur, int panjang, void *konteks);

void graphInit(Graph *g);
int  graphAdaSisi(const Graph *g, int u, int v);
int  graphTambahSisi(Graph *g, int u, int v);
void graphHapusVertex(Graph *g, int v);
int  graphBfs(const Graph *g, int asal, int urutan[], int level[], int parent[]);
int  graphDfs(const Graph *g, int asal, int urutan[]);
int  graphSemuaJalur(const Graph *g, int asal, int tujuan, int batas, AksiJalur aksi, void *konteks);
int  graphMuat(const char *namaFile, Graph *g);
int  graphSimpan(const char *namaFile, const Graph *g);
void graphBebaskan(Graph *g);

#endif
