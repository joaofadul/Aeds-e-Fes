#ifndef CLIENTE_H
#define CLIENTE_H

#define NOME_LEN 50
#define ENDERECO_LEN 100
#define TEL_LEN 20

typedef struct {
    int codigo;
    char nome[NOME_LEN];
    char endereco[ENDERECO_LEN];
    char telefone[TEL_LEN];
} Cliente;

/* Funções */
int gerarCodigoCliente();
int cadastrarCliente();
Cliente* buscarClientePorCodigo(int codigo); /* retorna malloc'd Cliente ou NULL */
Cliente* buscarClientePorNome(const char* nome);
void listarClientes();

#endif /* CLIENTE_H */
