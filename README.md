# PUSTAKAKU - Sistem Manajemen Perpustakaan Mini

- **Nama** : Muhammad Fikri Rasyid Setiawan
- **NIM**  : 612025008
- **Mata kuliah** : Algoritma dan Struktur Data - Tugas Rancang 2026

## Deskripsi
Aplikasi konsol Bahasa C untuk mengelola katalog, peminjaman, dan relasi antarbuku
perpustakaan. Seluruh materi Topik 1-8 dipakai sebagai bagian nyata dari sistem.

## Fitur dan Penerapan Materi
| Topik | Penerapan di PUSTAKAKU |
|---|---|
| 1. Refreshing C | Menu berbasis `switch`/loop, fungsi terpisah, validasi input (`bacaInt`, `bacaBaris`) |
| 2. Array, Pointer, File | `struct Buku`, array dinamis (`malloc`) dari traversal BST, pass-by-reference, data di `data/*.txt` |
| 3. Sorting | Bubble, Selection, Insertion; kriteria ID/judul/tahun/stok; ascending & descending |
| 4. Stack & Queue | Stack riwayat aksi + **undo**; queue antrean peminjaman saat stok habis |
| 5. Searching | Sequential search (judul), binary search (ID pada larik terurut), pesan jika tidak ditemukan |
| 6. Hash Table | Tabel akun (kunci username), fungsi hash djb2, collision ditangani *chaining* |
| 7. Tree | BST katalog: insert, search, delete (0/1/2 anak), pre/in/post-order |
| 8. Graph | Relasi buku (adjacency list): rekomendasi BFS per level, jelajah DFS, jalur terpendek, semua jalur (DFS backtracking) |

Tambahan: register/login/logout (password disimpan sebagai hash, bukan teks asli).

## Struktur Folder
```
include/  header (.h)     src/   sumber (.c)
data/     akun, buku, graph, antrean (.txt)     docs/  laporan PDF
```

## Kompilasi dan Menjalankan
Jalankan dari folder utama repositori (agar path `data/` terbaca):
```
gcc -std=c11 -Wall -Wextra src/*.c -Iinclude -o app
./app          (Windows: app.exe)
```

## Format Data
- `buku.txt`: `id|judul|pengarang|tahun|stok|total`
- `graph.txt`: baris 1 = jumlah relasi, lalu `idBuku1 idBuku2` per baris
- `akun.txt`: `username hashPassword`   - `antrean.txt`: `username idBuku`
