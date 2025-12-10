#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "quarto.h"
#include "estadia.h"
#include "utils.h"

#define QUARTOS_FILE "data/quartos.bin"

int cadastrarQuarto() {
    Quarto q;
    printf("Numero do quarto: ");
    scanf("%d", &q.numero);
    limparBuffer();

    /* verificar duplicidade */
    if (buscarQuartoPorNumero(q.numero) != NULL) {
        printf("Quarto com esse numero ja existe.\n");
        return 0;
    }

    printf("Capacidade (qtd hospedes): ");
    scanf("%d", &q.capacidade);
    printf("Valor da diaria: ");
    scanf("%f", &q.valorDiaria);
    limparBuffer();
    q.status = 0;

    FILE* f = fopen(QUARTOS_FILE, "ab");
    if (!f) { perror("Erro abrir arquivo quartos"); return 0; }
    fwrite(&q, sizeof(Quarto), 1, f);
    fclose(f);
    printf("Quarto cadastrado.\n");
    return 1;
}

Quarto* buscarQuartoPorNumero(int numero) {
    FILE* f = fopen(QUARTOS_FILE, "rb");
    if (!f) return NULL;
    Quarto tmp;
    while (fread(&tmp, sizeof(Quarto), 1, f) == 1) {
        if (tmp.numero == numero) {
            Quarto* res = malloc(sizeof(Quarto));
            *res = tmp;
            fclose(f);
            return res;
        }
    }
    fclose(f);
    return NULL;
}

void atualizarStatusQuarto(int numero, int status) {
    FILE* f = fopen(QUARTOS_FILE, "r+b");
    if (!f) { perror("Erro abrir quartos"); return; }
    Quarto tmp;
    while (fread(&tmp, sizeof(Quarto), 1, f) == 1) {
        if (tmp.numero == numero) {
            tmp.status = status;
            fseek(f, -sizeof(Quarto), SEEK_CUR);
            fwrite(&tmp, sizeof(Quarto), 1, f);
            fclose(f);
            return;
        }
    }
    fclose(f);
}

void listarQuartos() {
    FILE* f = fopen(QUARTOS_FILE, "rb");
    if (!f) {
        printf("Nenhum quarto cadastrado.\n");
        return;
    }
    Quarto tmp;
    printf("=== Lista de Quartos ===\n");
    while (fread(&tmp, sizeof(Quarto), 1, f) == 1) {
        printf("Numero: %d | Capacidade: %d | Valor: %.2f | Status: %s\n",
               tmp.numero, tmp.capacidade, tmp.valorDiaria, tmp.status ? "OCUPADO" : "DESOCUPADO");
    }
    fclose(f);
}

/* Procura quarto disponível com capacidade >= qtdHospedes e sem estadia no periodo */
Quarto* buscarQuartoDisponivel(int qtdHospedes, const char* dataEntrada, const char* dataSaida) {
    FILE* f = fopen(QUARTOS_FILE, "rb");
    if (!f) return NULL;
    Quarto tmp;
    while (fread(&tmp, sizeof(Quarto), 1, f) == 1) {
        if (tmp.capacidade >= qtdHospedes && tmp.status == 0) {
            /* verificar se existe estadia conflituosa nesse periodo para esse quarto */
            if (!estadiaConflitoParaQuarto(tmp.numero, dataEntrada, dataSaida)) {
                Quarto* res = malloc(sizeof(Quarto));
                *res = tmp;
                fclose(f);
                return res;
            }
        }
    }
    fclose(f);
    return NULL;
}
