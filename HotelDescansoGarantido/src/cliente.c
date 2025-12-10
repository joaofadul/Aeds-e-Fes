#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cliente.h"

#define CLIENTES_FILE "data/clientes.bin"

int gerarCodigoCliente() {
    FILE* f = fopen(CLIENTES_FILE, "rb");
    int max = 0;
    if (!f) return 1;
    Cliente tmp;
    while (fread(&tmp, sizeof(Cliente), 1, f) == 1) {
        if (tmp.codigo > max) max = tmp.codigo;
    }
    fclose(f);
    return max + 1;
}

int cadastrarCliente() {
    Cliente c;
    c.codigo = gerarCodigoCliente();
    printf("Código gerado para o cliente: %d\n", c.codigo);
    printf("Nome: ");
    fgets(c.nome, NOME_LEN, stdin);
    c.nome[strcspn(c.nome, "\n")] = 0;
    printf("Endereco: ");
    fgets(c.endereco, ENDERECO_LEN, stdin);
    c.endereco[strcspn(c.endereco, "\n")] = 0;
    printf("Telefone: ");
    fgets(c.telefone, TEL_LEN, stdin);
    c.telefone[strcspn(c.telefone, "\n")] = 0;

    /* verificar duplicidade codigo (não necessário se gerado automaticamente) */

    FILE* f = fopen(CLIENTES_FILE, "ab");
    if (!f) {
        perror("Erro ao abrir arquivo de clientes");
        return 0;
    }
    fwrite(&c, sizeof(Cliente), 1, f);
    fclose(f);
    printf("Cliente cadastrado com sucesso.\n");
    return 1;
}

/* retorna malloc'd Cliente — lembrar de free() */
Cliente* buscarClientePorCodigo(int codigo) {
    FILE* f = fopen(CLIENTES_FILE, "rb");
    if (!f) return NULL;
    Cliente tmp;
    while (fread(&tmp, sizeof(Cliente), 1, f) == 1) {
        if (tmp.codigo == codigo) {
            Cliente* res = malloc(sizeof(Cliente));
            *res = tmp;
            fclose(f);
            return res;
        }
    }
    fclose(f);
    return NULL;
}

Cliente* buscarClientePorNome(const char* nome) {
    FILE* f = fopen(CLIENTES_FILE, "rb");
    if (!f) return NULL;
    Cliente tmp;
    while (fread(&tmp, sizeof(Cliente), 1, f) == 1) {
        if (strcasestr(tmp.nome, nome) != NULL) {
            Cliente* res = malloc(sizeof(Cliente));
            *res = tmp;
            fclose(f);
            return res;
        }
    }
    fclose(f);
    return NULL;
}

void listarClientes() {
    FILE* f = fopen(CLIENTES_FILE, "rb");
    if (!f) {
        printf("Nenhum cliente cadastrado ainda.\n");
        return;
    }
    Cliente tmp;
    printf("=== Lista de Clientes ===\n");
    while (fread(&tmp, sizeof(Cliente), 1, f) == 1) {
        printf("Codigo: %d | Nome: %s | Endereco: %s | Telefone: %s\n",
               tmp.codigo, tmp.nome, tmp.endereco, tmp.telefone);
    }
    fclose(f);
}
