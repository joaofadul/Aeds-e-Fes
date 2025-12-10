# Hotel Descanso Garantido
Projeto para as disciplinas de Fundamentos de Engenharia de Software e Algoritmos e Estruturas de Dados I.

# 🛎️ Sistema de Gestão — Hotel Descanso Garantido  
Trabalho Interdisciplinar — Fundamentos de Engenharia de Software (FES)  
e Algoritmos e Estruturas de Dados I (AEDs I)  
PUC Minas — 2025

---

# 👥 Integrantes do Grupo
- **Lucas Alves Rabelo**  
- **João Paulo de Freitas**  
- **Victor Gabriel**  
- **Stèvão Guadanini**

---

# 🎯 Objetivo do Projeto
Desenvolver um sistema completo para gerenciar clientes, funcionários, quartos e estadias do **Hotel Descanso Garantido**, garantindo:

✔ Persistência dos dados  
✔ Integridade das reservas  
✔ Operações CRUD completas  
✔ Validações essenciais  
✔ Manipulação correta de arquivos binários  
✔ Uso de técnicas de programação estruturada em C  
✔ Organização modular do código  

O sistema resolve problemas que o hotel enfrentava devido ao uso de planilhas e anotações manuais, automatizando cadastros, estadias e controle de quartos.

---

# 🧱 Estrutura do Projeto

# 🛎️ Sistema de Gestão — Hotel Descanso Garantido  
Trabalho Interdisciplinar — Fundamentos de Engenharia de Software (FES)  
e Algoritmos e Estruturas de Dados I (AEDs I)  
PUC Minas — 2025

---

# 👥 Integrantes do Grupo
- **Lucas Alves Rabelo**  
- **João Paulo de Freitas**  
- **Victor Gabriel**  
- **Stèvão Guadanini**

---

# 🎯 Objetivo do Projeto
Desenvolver um sistema completo para gerenciar clientes, funcionários, quartos e estadias do **Hotel Descanso Garantido**, garantindo:

✔ Persistência dos dados  
✔ Integridade das reservas  
✔ Operações CRUD completas  
✔ Validações essenciais  
✔ Manipulação correta de arquivos binários  
✔ Uso de técnicas de programação estruturada em C  
✔ Organização modular do código  

O sistema resolve problemas que o hotel enfrentava devido ao uso de planilhas e anotações manuais, automatizando cadastros, estadias e controle de quartos.

---

# 🧱 Estrutura do Projeto
HotelDescansoGarantido/
│
├── src/ # Código fonte (.c)
│ ├── main.c
│ ├── menu.c
│ ├── cliente.c
│ ├── funcionario.c
│ ├── quarto.c
│ ├── estadia.c
│ └── utils.c
│
├── include/ # Headers (.h)
│ ├── menu.h
│ ├── cliente.h
│ ├── funcionario.h
│ ├── quarto.h
│ ├── estadia.h
│ └── utils.h
│
├── data/ # Persistência em arquivos binários
│ ├── clientes.bin
│ ├── funcionarios.bin
│ ├── quartos.bin
│ └── estadias.bin
│
├── docs/ # Documentação do projeto
│ ├── requisitos.md
│ ├── arquitetura.md
│ ├── documentacao_modulos.md
│ ├── backlog_sprint_1.md
│ ├── backlog_sprint_2.md
│ ├── backlog_sprint_3.md
│ └── outros…
│
├── tests/ # Casos de teste e relatórios
│ ├── casos_teste.md
│ └── relatorio_execucao.md
│
└── Makefile # Script de compilação


---

# 📝 Requisitos Atendidos

### ✔ Cadastros:
- Cliente  
- Funcionário  
- Quarto  
- Estadia (com validações)

### ✔ Busca e Listagem:
- Por nome ou código  
- Exibir todas as estadias de um cliente  

### ✔ Regras de Negócio:
- Não permitir dois clientes com o mesmo código  
- Não permitir dois funcionários com o mesmo código  
- Quarto só pode receber estadia se estiver **desocupado**  
- Não pode haver **conflito de datas** no mesmo quarto  
- Atualização automática do status do quarto  
- Pontuação de fidelidade (10 pontos por diária)

### ✔ Persistência:
Todos os dados são salvos em arquivos binários:

---

# 📝 Requisitos Atendidos

### ✔ Cadastros:
- Cliente  
- Funcionário  
- Quarto  
- Estadia (com validações)

### ✔ Busca e Listagem:
- Por nome ou código  
- Exibir todas as estadias de um cliente  

### ✔ Regras de Negócio:
- Não permitir dois clientes com o mesmo código  
- Não permitir dois funcionários com o mesmo código  
- Quarto só pode receber estadia se estiver **desocupado**  
- Não pode haver **conflito de datas** no mesmo quarto  
- Atualização automática do status do quarto  
- Pontuação de fidelidade (10 pontos por diária)

### ✔ Persistência:
Todos os dados são salvos em arquivos binários:

---

# 📝 Requisitos Atendidos

### ✔ Cadastros:
- Cliente  
- Funcionário  
- Quarto  
- Estadia (com validações)

### ✔ Busca e Listagem:
- Por nome ou código  
- Exibir todas as estadias de um cliente  

### ✔ Regras de Negócio:
- Não permitir dois clientes com o mesmo código  
- Não permitir dois funcionários com o mesmo código  
- Quarto só pode receber estadia se estiver **desocupado**  
- Não pode haver **conflito de datas** no mesmo quarto  
- Atualização automática do status do quarto  
- Pontuação de fidelidade (10 pontos por diária)

### ✔ Persistência:
Todos os dados são salvos em arquivos binários:
data/clientes.bin
data/funcionarios.bin
data/quartos.bin
data/estadias.bin


# 📋 Funcionalidades Implementadas

## Clientes
- Cadastro
- Busca por nome e código
- Listagem geral

## Funcionários
- Cadastro
- Busca por nome e código
- Listagem geral

## Quartos
- Cadastro de quartos
- Verificação de ocupação
- Listagem completa

## Estadias
- Cadastro com validações:
  - Cliente deve existir
  - Funcionário deve existir (no atendimento)
  - Quarto deve existir
  - Quarto deve estar desocupado
  - Não pode haver conflito de datas no mesmo quarto
- Cálculo automático de:
  - Quantidade de diárias
  - Valor total
  - Pontos de fidelidade (10 por diária)
- Baixa da estadia (checkout)
- Liberação do quarto
- Listagem por cliente (nome ou código)

## Utilidades (utils)
- Validação de datas (formato e existência)
- Cálculo de diferença de dias
- Limpeza de buffer interno
- Mensagens auxiliares

# 🧪 Testes
A pasta tests/ contém:
- casos_teste.md
- relatorio_execucao.md

Testes incluem:
- Cadastro de entidades
- Conflito de datas
- Fidelidade
- Checkout
- Persistência em binário

# 📚 Documentação
Docs incluídos:
- requisitos.md
- arquitetura.md
- documentacao_modulos.md
- backlog_sprint_1.md (Lucas Alves Rabelo)
- backlog_sprint_2.md (João Paulo de Freitas)
- backlog_sprint_3.md (Victor Gabriel & Stèvão Guadanini)

# 🎬 Apresentação
O vídeo deve mostrar:
1. Cadastro de cliente, funcionário e quarto
2. Cadastro de estadia
3. Conflito de datas
4. Checkout
5. Pontos de fidelidade
6. Estrutura do projeto
7. Explicação das sprints

Duração sugerida: 5–7 minutos.

# ✔ Conclusão
O projeto atende integralmente:
- Modularização
- Regras de negócio
- Arquivos binários
- Testes
- Documentação
- Divisão em sprints
- Compilação organizada

  Guia de Compilação — Hotel Descanso Garantido
1) Pré-requisitos
- GCC instalado
- No Windows, usar MinGW (mingw32-make)
- Em Linux/Mac, make geralmente já instalado
2) Compilar com Makefile
Windows (MinGW): mingw32-make
Linux/Mac: make
3) Executar o programa
Windows: ./hotel.exe
Linux/Mac: ./hotel
4) Compilar manualmente (sem Makefile)
Windows: gcc src/*.c -Iinclude -o hotel.exe
Linux/Mac: gcc src/*.c -Iinclude -o hotel
Para executar: ./hotel
