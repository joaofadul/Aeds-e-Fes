# Requisitos do Sistema — Hotel Descanso Garantido

## Visão Geral
Desenvolver um sistema em C para gerenciar clientes, funcionários, quartos e estadias do Hotel Descanso Garantido. Dados persistidos em arquivos binários de acesso direto.

## Entidades / Campos obrigatórios
- **CLIENTE**
  - código (inteiro, único)
  - nome (string)
  - endereço (string)
  - telefone (string)

- **FUNCIONARIO**
  - código (inteiro, único)
  - nome (string)
  - telefone (string)
  - cargo (string) — (recepcionista, auxiliar de limpeza, garçom, gerente, etc.)
  - salário (float)

- **QUARTO**
  - número (inteiro, único)
  - quantidade de hóspedes (capacidade, inteiro)
  - valor da diária (float)
  - status (inteiro ou enum: 0 = desocupado, 1 = ocupado)

- **ESTADIA**
  - código da estadia (inteiro, único)
  - data de entrada (YYYY-MM-DD)
  - data de saída (YYYY-MM-DD)
  - quantidade de diárias (inteiro)
  - código do cliente (inteiro, FK para CLIENTE)
  - número do quarto (inteiro, FK para QUARTO)
  - ativo (1 = em andamento / ocupado, 0 = finalizada)

## Regras de Negócio
1. Antes de cadastrar uma estadia, o cliente e o quarto devem existir.
2. Só é possível cadastrar estadia em quarto com status **desocupado**.
3. Não pode existir mais de uma estadia para o mesmo quarto com períodos que se sobreponham.
4. Diárias começam às 14:00 do dia de entrada e terminam às 12:00 do dia de saída — para cálculo de quantidade de diárias considere somente as datas (dataSaida > dataEntrada).
5. Para cada diária, o cliente recebe **10 pontos de fidelidade**. O total de pontos é a soma de todas as diárias em todas as estadias do cliente.
6. Os códigos (cliente, funcionário, estadia) podem ser gerados automaticamente pelo sistema (incremento do maior código presente no arquivo).
7. Todas as informações devem ser persistidas em arquivos binários (estruturas heterogêneas). Deve haver leitura e escrita nesses arquivos.
8. O sistema deve validar formatos de data (`YYYY-MM-DD`) e períodos inválidos (saída <= entrada).
9. Ao dar baixa em uma estadia, calcular e mostrar o valor total (valorDiaria * qtdDiarias) e marcar o quarto como desocupado.
10. Deve haver funções de pesquisa por código ou nome para cliente e funcionário; e listagem das estadias de um cliente.

## Requisitos Não-Funcionais
- Linguagem: C (padrão C11 recomendado).
- Compilação com GCC (Makefile provido).
- Arquitetura modular: separar headers (.h) e implementação (.c).
- Uso de arquivos binários para persistência.
- Documentação das sprints (backlog e responsáveis).
- Casos de teste e relatório de execução.

## Entregáveis
- Código-fonte (.c / .h)
- Makefile funcional
- Arquivos binários em `data/` contendo dados de teste (opcionalmente populados)
- Documentação (docs/)
- Casos de teste e relatório (tests/)
- Apresentação gravada (video) com participação de todos

