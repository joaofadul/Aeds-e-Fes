#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estadia.h"
#include "cliente.h"
#include "quarto.h"
#include "utils.h"

#define ESTADIAS_FILE "data/estadias.bin"
#define QUARTOS_FILE "data/quartos.bin"
#define CLIENTES_FILE "data/clientes.bin"

int gerarCodigoEstadia() {
    FILE* f = fopen(ESTADIAS_FILE, "rb");
    int max = 0;
    if (!f) return 1;
    Estadia tmp;
    while (fread(&tmp, sizeof(Estadia), 1, f) == 1) {
        if (tmp.codigoEstadia > max) max = tmp.codigoEstadia;
    }
    fclose(f);
    return max + 1;
}

/* verifica se há estadia para o mesmo quarto com período conflituoso */
/* retorna 1 se há conflito */
int estadiaConflitoParaQuarto(int numeroQuarto, const char* entrada, const char* saida) {
    FILE* f = fopen(ESTADIAS_FILE, "rb");
    if (!f) return 0;
    Estadia e;
    int entDias, saiDias;
    while (fread(&e, sizeof(Estadia), 1, f) == 1) {
        if (e.numeroQuarto != numeroQuarto) continue;
        if (!e.ativo) continue; /* estadia finalizada não conflita */
        /* simplificação: se intervals overlap -> conflito */
        /* converter a datas para dias desde epoch via diffDias comparativo */
        /* vamos usar diffDias para checar ordem */
        /* se entrada < e.dataSaida && saida > e.dataEntrada -> overlap */
        if (diffDias(entrada, e.dataSaida) <= 0) {
            /* entrada >= e.dataSaida -> não overlap (ou igual) */
        }
        /* Implementação mais simples e robusta: comparar via mktime */
        struct tm tm1 = {0}, tm2 = {0}, tm3 = {0}, tm4 = {0};
        sscanf(entrada, "%4d-%2d-%2d", &tm1.tm_year, &tm1.tm_mon, &tm1.tm_mday);
        sscanf(saida, "%4d-%2d-%2d", &tm2.tm_year, &tm2.tm_mon, &tm2.tm_mday);
        sscanf(e.dataEntrada, "%4d-%2d-%2d", &tm3.tm_year, &tm3.tm_mon, &tm3.tm_mday);
        sscanf(e.dataSaida, "%4d-%2d-%2d", &tm4.tm_year, &tm4.tm_mon, &tm4.tm_mday);
        tm1.tm_year -= 1900; tm1.tm_mon -= 1;
        tm2.tm_year -= 1900; tm2.tm_mon -= 1;
        tm3.tm_year -= 1900; tm3.tm_mon -= 1;
        tm4.tm_year -= 1900; tm4.tm_mon -= 1;
        time_t a = mktime(&tm1);
        time_t b = mktime(&tm2);
        time_t c = mktime(&tm3);
        time_t d = mktime(&tm4);
        if (a == (time_t)-1 || b == (time_t)-1 || c == (time_t)-1 || d == (time_t)-1) continue;
        /* overlap if a < d && b > c */
        if (difftime(a, d) < 0 && difftime(b, c) > 0) {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

int cadastrarEstadia() {
    Estadia e;
    printf("Codigo do cliente: ");
    scanf("%d", &e.codigoCliente);
    limparBuffer();

    Cliente* c = buscarClientePorCodigo(e.codigoCliente);
    if (!c) {
        printf("Cliente nao encontrado. Cadastre o cliente primeiro.\n");
        return 0;
    }
    free(c);

    int qtdHospedes;
    printf("Quantidade de hospedes: ");
    scanf("%d", &qtdHospedes);
    limparBuffer();

    printf("Data de entrada (YYYY-MM-DD): ");
    fgets(e.dataEntrada, 11, stdin);
    e.dataEntrada[strcspn(e.dataEntrada, "\n")] = 0;
    printf("Data de saida (YYYY-MM-DD): ");
    fgets(e.dataSaida, 11, stdin);
    e.dataSaida[strcspn(e.dataSaida, "\n")] = 0;

    if (!validarDataFormato(e.dataEntrada) || !validarDataFormato(e.dataSaida)) {
        printf("Formato de data invalido.\n");
        return 0;
    }
    int dias = diffDias(e.dataEntrada, e.dataSaida);
    if (dias <= 0) {
        printf("Periodo invalido (data de saida deve ser posterior a entrada).\n");
        return 0;
    }
    e.qtdDiarias = dias;
    /* encontrar quarto */
    Quarto* q = buscarQuartoDisponivel(qtdHospedes, e.dataEntrada, e.dataSaida);
    if (!q) {
        printf("Nenhum quarto disponivel para esse periodo e quantidade de hospedes.\n");
        return 0;
    }

    e.numeroQuarto = q->numero;
    free(q);

    e.codigoEstadia = gerarCodigoEstadia();
    e.ativo = 1;

    FILE* f = fopen(ESTADIAS_FILE, "ab");
    if (!f) { perror("Erro abrir arquivo estadias"); return 0; }
    fwrite(&e, sizeof(Estadia), 1, f);
    fclose(f);

    /* atualizar status do quarto para ocupado */
    atualizarStatusQuarto(e.numeroQuarto, 1);

    printf("Estadia cadastrada com sucesso! Codigo: %d | Quarto: %d | Diarias: %d\n",
           e.codigoEstadia, e.numeroQuarto, e.qtdDiarias);
    return 1;
}

int baixarEstadia(int codigoEstadia) {
    FILE* f = fopen(ESTADIAS_FILE, "r+b");
    if (!f) { perror("Erro abrir estadias"); return 0; }
    Estadia e;
    while (fread(&e, sizeof(Estadia), 1, f) == 1) {
        if (e.codigoEstadia == codigoEstadia && e.ativo) {
            /* calcular valor */
            Quarto* q = buscarQuartoPorNumero(e.numeroQuarto);
            if (!q) { printf("Quarto nao encontrado!\n"); fclose(f); return 0; }
            float total = q->valorDiaria * e.qtdDiarias;
            free(q);

            printf("Valor total a pagar: R$ %.2f (%.d diarias)\n", total, e.qtdDiarias);

            /* marcar como finalizada */
            e.ativo = 0;
            fseek(f, -sizeof(Estadia), SEEK_CUR);
            fwrite(&e, sizeof(Estadia), 1, f);
            fclose(f);

            /* atualizar quarto para desocupado */
            atualizarStatusQuarto(e.numeroQuarto, 0);
            return 1;
        }
    }
    fclose(f);
    printf("Estadia nao encontrada ou ja finalizada.\n");
    return 0;
}

void listarEstadiasPorClienteCodigo(int codigoCliente) {
    FILE* f = fopen(ESTADIAS_FILE, "rb");
    if (!f) { printf("Nenhuma estadia registrada.\n"); return; }
    Estadia e;
    printf("=== Estadias do cliente %d ===\n", codigoCliente);
    while (fread(&e, sizeof(Estadia), 1, f) == 1) {
        if (e.codigoCliente == codigoCliente) {
            printf("CodigoEstadia: %d | Quarto: %d | Entrada: %s | Saida: %s | Diarias: %d | Ativo: %s\n",
                   e.codigoEstadia, e.numeroQuarto, e.dataEntrada, e.dataSaida, e.qtdDiarias, e.ativo ? "SIM" : "NAO");
        }
    }
    fclose(f);
}

void listarEstadiasPorClienteNome(const char* nome) {
    /* buscar cliente por nome (primeiro encontrado) */
    Cliente* c = buscarClientePorNome(nome);
    if (!c) { printf("Cliente nao encontrado.\n"); return; }
    listarEstadiasPorClienteCodigo(c->codigo);
    free(c);
}

int calcularPontosFidelidade(int codigoCliente) {
    FILE* f = fopen(ESTADIAS_FILE, "rb");
    if (!f) return 0;
    Estadia e;
    int pontos = 0;
    while (fread(&e, sizeof(Estadia), 1, f) == 1) {
        if (e.codigoCliente == codigoCliente) {
            pontos += e.qtdDiarias * 10;
        }
    }
    fclose(f);
    return pontos;
}
