#ifndef ESTADIA_H
#define ESTADIA_H

typedef struct {
    int codigoEstadia;
    char dataEntrada[11]; /* "YYYY-MM-DD" */
    char dataSaida[11];
    int qtdDiarias;
    int codigoCliente;
    int numeroQuarto;
    int ativo; /* 1 = em andamento (ocupado), 0 = finalizada */
} Estadia;

/* Funções */
int gerarCodigoEstadia();
int cadastrarEstadia();
int baixarEstadia(int codigoEstadia); /* retorna 1 se sucesso */
void listarEstadiasPorClienteCodigo(int codigoCliente);
void listarEstadiasPorClienteNome(const char* nome);
int calcularPontosFidelidade(int codigoCliente);

#endif /* ESTADIA_H */
