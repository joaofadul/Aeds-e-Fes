#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include "utils.h"

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* valida formato básico YYYY-MM-DD e retorna 1 se ok */
int validarDataFormato(const char* data) {
    if (!data) return 0;
    if (strlen(data) != 10) return 0;
    if (data[4] != '-' || data[7] != '-') return 0;
    /* checar dígitos */
    for (int i = 0; i < 10; i++) {
        if (i==4 || i==7) continue;
        if (data[i] < '0' || data[i] > '9') return 0;
    }
    return 1;
}

/* diferença em dias entre dataInicio e dataFim (dataFim > dataInicio) */
int diffDias(const char* dataInicio, const char* dataFim) {
    struct tm tm_start = {0}, tm_end = {0};
    if (!validarDataFormato(dataInicio) || !validarDataFormato(dataFim)) return -1;

    sscanf(dataInicio, "%4d-%2d-%2d", &tm_start.tm_year, &tm_start.tm_mon, &tm_start.tm_mday);
    sscanf(dataFim, "%4d-%2d-%2d", &tm_end.tm_year, &tm_end.tm_mon, &tm_end.tm_mday);

    tm_start.tm_year -= 1900; tm_start.tm_mon -= 1;
    tm_end.tm_year -= 1900; tm_end.tm_mon -= 1;

    time_t t1 = mktime(&tm_start);
    time_t t2 = mktime(&tm_end);
    if (t1 == (time_t)-1 || t2 == (time_t)-1) return -1;

    double seconds = difftime(t2, t1);
    int dias = (int)(seconds / (24*3600));
    return dias;
}
