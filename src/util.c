#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "util.h"

int bacaBaris(const char *prompt, char *buffer, size_t ukuran)
{
    size_t panjang;
    char *awal;
    int c;

    if (prompt != NULL) {
        printf("%s", prompt);
        fflush(stdout);
    }
    if (fgets(buffer, (int)ukuran, stdin) == NULL) {
        buffer[0] = '\0';
        return 0;
    }
    panjang = strlen(buffer);
    if (panjang > 0 && buffer[panjang - 1] == '\n') {
        buffer[panjang - 1] = '\0';
    } else {
        while ((c = getchar()) != '\n' && c != EOF) { /* buang sisa baris */ }
    }
    panjang = strlen(buffer);
    while (panjang > 0 && isspace((unsigned char)buffer[panjang - 1])) {
        buffer[--panjang] = '\0';
    }
    awal = buffer;
    while (*awal != '\0' && isspace((unsigned char)*awal)) awal++;
    if (awal != buffer) memmove(buffer, awal, strlen(awal) + 1);
    return 1;
}

int bacaInt(const char *prompt, int minimal, int maksimal, int *hasil)
{
    char buffer[MAX_INPUT];
    char *akhir;
    long nilai;

    for (;;) {
        if (!bacaBaris(prompt, buffer, sizeof buffer)) return 0;
        errno = 0;
        nilai = strtol(buffer, &akhir, 10);
        if (buffer[0] == '\0' || *akhir != '\0' || errno != 0 ||
            nilai < minimal || nilai > maksimal) {
            printf("  [!] Input tidak valid. Masukkan angka %d-%d.\n", minimal, maksimal);
            continue;
        }
        *hasil = (int)nilai;
        return 1;
    }
}

int bacaYaTidak(const char *prompt)
{
    char buffer[MAX_INPUT];

    for (;;) {
        if (!bacaBaris(prompt, buffer, sizeof buffer)) return 0;
        if (strcmp(buffer, "y") == 0 || strcmp(buffer, "Y") == 0) return 1;
        if (strcmp(buffer, "t") == 0 || strcmp(buffer, "T") == 0) return 0;
        printf("  [!] Jawab dengan y atau t.\n");
    }
}

void tungguEnter(void)
{
    char buffer[MAX_INPUT];
    bacaBaris("\nTekan Enter untuk lanjut...", buffer, sizeof buffer);
}

int mengandungTeks(const char *teks, const char *kata)
{
    size_t i, j, pt = strlen(teks), pk = strlen(kata);

    if (pk == 0) return 1;
    for (i = 0; i + pk <= pt; i++) {
        for (j = 0; j < pk; j++) {
            if (tolower((unsigned char)teks[i + j]) != tolower((unsigned char)kata[j])) break;
        }
        if (j == pk) return 1;
    }
    return 0;
}

int bandingTeksAbaikanKapital(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0') {
        int selisih = tolower((unsigned char)*a) - tolower((unsigned char)*b);
        if (selisih != 0) return selisih;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

int tanpaSpasi(const char *teks)
{
    for (; *teks != '\0'; teks++) {
        if (isspace((unsigned char)*teks)) return 0;
    }
    return 1;
}
