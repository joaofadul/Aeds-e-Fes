#ifndef QUARTO_H
#define QUARTO_H

typedef struct {
    int numero;
    int capacidade;
    float valorDiaria;
    int status; /* 0 = desocupado, 1 = ocupado */
} Quarto;

/* Funções */
int cadastrarQuarto();
Quarto* buscarQuartoPorNumero(int numero);
Quarto* buscarQuartoDisponivel(int qtdHospedes, const char* dataEntrada, const char* dataSaida);
void atualizarStatusQuarto(int numero, int status);
void listarQuartos();

#endif /* QUARTO_H */
