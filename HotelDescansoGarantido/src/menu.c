#include <stdio.h>
#include <stdlib.h>
#include "menu.h"
#include "cliente.h"
#include "funcionario.h"
#include "quarto.h"
#include "estadia.h"
#include "utils.h"

void menuPrincipal() {
    int opc = 0;
    do {
        printf("\n=== HOTEL DESCANSO GARANTIDO ===\n");
        printf("1. Cadastrar Cliente\n");
        printf("2. Cadastrar Funcionario\n");
        printf("3. Cadastrar Quarto\n");
        printf("4. Cadastrar Estadia\n");
        printf("5. Dar baixa em Estadia\n");
        printf("6. Pesquisar Cliente (codigo/nome)\n");
        printf("7. Pesquisar Funcionario (codigo/nome)\n");
        printf("8. Listar Estadias por Cliente\n");
        printf("9. Calcular Pontos Fidelidade\n");
        printf("10. Listar Clientes\n");
        printf("11. Listar Funcionarios\n");
        printf("12. Listar Quartos\n");
        printf("0. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opc);
        limparBuffer();
        switch (opc) {
            case 1: cadastrarCliente(); break;
            case 2: cadastrarFuncionario(); break;
            case 3: cadastrarQuarto(); break;
            case 4: cadastrarEstadia(); break;
            case 5: {
                int cod;
                printf("Codigo da estadia para dar baixa: ");
                scanf("%d", &cod);
                limparBuffer();
                baixarEstadia(cod);
                break;
            }
            case 6: {
                char s[60];
                printf("Digite nome ou codigo do cliente: ");
                fgets(s, 60, stdin);
                s[strcspn(s, "\n")] = 0;
                int cod = atoi(s);
                if (cod > 0) {
                    Cliente* c = buscarClientePorCodigo(cod);
                    if (c) {
                        printf("Codigo: %d | Nome: %s | End: %s | Tel: %s\n", c->codigo, c->nome, c->endereco, c->telefone);
                        free(c);
                    } else printf("Cliente nao encontrado.\n");
                } else {
                    Cliente* c = buscarClientePorNome(s);
                    if (c) {
                        printf("Codigo: %d | Nome: %s | End: %s | Tel: %s\n", c->codigo, c->nome, c->endereco, c->telefone);
                        free(c);
                    } else printf("Cliente nao encontrado.\n");
                }
                break;
            }
            case 7: {
                char s[60];
                printf("Digite nome ou codigo do funcionario: ");
                fgets(s, 60, stdin);
                s[strcspn(s, "\n")] = 0;
                int cod = atoi(s);
                if (cod > 0) {
                    Funcionario* f = buscarFuncionarioPorCodigo(cod);
                    if (f) {
                        printf("Codigo: %d | Nome: %s | Tel: %s | Cargo: %s | Salario: %.2f\n",
                               f->codigo, f->nome, f->telefone, f->cargo, f->salario);
                        free(f);
                    } else printf("Funcionario nao encontrado.\n");
                } else {
                    Funcionario* f = buscarFuncionarioPorNome(s);
                    if (f) {
                        printf("Codigo: %d | Nome: %s | Tel: %s | Cargo: %s | Salario: %.2f\n",
                               f->codigo, f->nome, f->telefone, f->cargo, f->salario);
                        free(f);
                    } else printf("Funcionario nao encontrado.\n");
                }
                break;
            }
            case 8: {
                char s[60];
                printf("Digite nome ou codigo do cliente: ");
                fgets(s, 60, stdin);
                s[strcspn(s, "\n")] = 0;
                int cod = atoi(s);
                if (cod > 0) listarEstadiasPorClienteCodigo(cod);
                else listarEstadiasPorClienteNome(s);
                break;
            }
            case 9: {
                int cod;
                printf("Codigo do cliente para calcular pontos: ");
                scanf("%d", &cod);
                limparBuffer();
                int pontos = calcularPontosFidelidade(cod);
                printf("Cliente %d possui %d pontos.\n", cod, pontos);
                break;
            }
            case 10: listarClientes(); break;
            case 11: listarFuncionarios(); break;
            case 12: listarQuartos(); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opcao invalida.\n"); break;
        }
    } while (opc != 0);
}
