#ifndef UTIL_H
#define UTIL_H

#include <stddef.h>

#define MAX_INPUT 128


int  bacaBaris(const char *prompt, char *buffer, size_t ukuran);
int  bacaInt(const char *prompt, int minimal, int maksimal, int *hasil);
int  bacaYaTidak(const char *prompt);
void tungguEnter(void);

int  mengandungTeks(const char *teks, const char *kata);
int  bandingTeksAbaikanKapital(const char *a, const char *b);
int  tanpaSpasi(const char *teks);

#endif
