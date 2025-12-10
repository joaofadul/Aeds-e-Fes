#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "funcionario.h"

#define FUNCIONARIOS_FILE "data/funcionarios.bin"

int gerarCodigoFuncionario() {
    FILE* f = fopen(FUNCIONARIOS_FILE, "rb");
    int max = 0;
    if (!f) return 1;
    Funcionario tmp;
    while (fread(&tmp, sizeof(Funcionario), 1, f) == 1) {
        if (tmp.codigo > max) max = tmp.codigo;
    }
    fclose(f);
    return max + 1;
}

int cadastrarFuncionario() {
    Funcionario fct;
    fct.codigo = gerarCodigoFuncionario();
    printf("Código gerado para o funcionario: %d\n", fct.codigo);
    printf("Nome: ");
    fgets(fct.nome, NOME_LEN, stdin);
    fct.nome[strcspn(fct.nome, "\n")] = 0;
    printf("Telefone: ");
    fgets(fct.telefone, TEL_LEN, stdin);
    fct.telefone[strcspn(fct.telefone, "\n")] = 0;
    printf("Cargo: ");
    fgets(fct.cargo, CARGO_LEN, stdin);
    fct.cargo[strcspn(fct.cargo, "\n")] = 0;
    printf("Salario: ");
    scanf("%f", &fct.salario);
    limparBuffer();

    FILE* f = fopen(FUNCIONARIOS_FILE, "ab");
    if (!f) { perror("Erro abrir arquivo funcionarios"); return 0; }
    fwrite(&fct, sizeof(Funcionario), 1, f);
    fclose(f);
    printf("Funcionario cadastrado.\n");
    return 1;
}

Funcionario* buscarFuncionarioPorCodigo(int codigo) {
    FILE* f = fopen(FUNCIONARIOS_FILE, "rb");
    if (!f) return NULL;
    Funcionario tmp;
    while (fread(&tmp, sizeof(Funcionario), 1, f) == 1) {
        if (tmp.codigo == codigo) {
            Funcionario* res = malloc(sizeof(Funcionario));
            *res = tmp;
            fclose(f);
            return res;
        }
    }
    fclose(f);
    return NULL;
}

Funcionario* buscarFuncionarioPorNome(const char* nome) {
    FILE* f = fopen(FUNCIONARIOS_FILE, "rb");
    if (!f) return NULL;
    Funcionario tmp;
    while (fread(&tmp, sizeof(Funcionario), 1, f) == 1) {
        if (strcasestr(tmp.nome, nome) != NULL) {
            Funcionario* res = malloc(sizeof(Funcionario));
            *res = tmp;
            fclose(f);
            return res;
        }
    }
    fclose(f);
    return NULL;
}

void listarFuncionarios() {
    FILE* f = fopen(FUNCIONARIOS_FILE, "rb");
    if (!f) {
        printf("Nenhum funcionario cadastrado ainda.\n");
        return;
    }
    Funcionario tmp;
    printf("=== Lista de Funcionarios ===\n");
    while (fread(&tmp, sizeof(Funcionario), 1, f) == 1) {
        printf("Codigo: %d | Nome: %s | Telefone: %s | Cargo: %s | Salario: %.2f\n",
               tmp.codigo, tmp.nome, tmp.telefone, tmp.cargo, tmp.salario);
    }
    fclose(f);
}
