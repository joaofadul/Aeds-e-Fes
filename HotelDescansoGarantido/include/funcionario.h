#ifndef FUNCIONARIO_H
#define FUNCIONARIO_H

#define CARGO_LEN 30

#include "cliente.h"

typedef struct {
    int codigo;
    char nome[NOME_LEN];
    char telefone[TEL_LEN];
    char cargo[CARGO_LEN];
    float salario;
} Funcionario;


int gerarCodigoFuncionario();
int cadastrarFuncionario();
Funcionario* buscarFuncionarioPorCodigo(int codigo);
Funcionario* buscarFuncionarioPorNome(const char* nome);
void listarFuncionarios();

#endif 
