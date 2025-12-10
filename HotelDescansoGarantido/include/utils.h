#ifndef UTILS_H
#define UTILS_H

#include <time.h>

int diffDias(const char* dataInicio, const char* dataFim);
/* parse "YYYY-MM-DD" -> tm struct */
int validarDataFormato(const char* data);
void limparBuffer();

#endif /* UTILS_H */
