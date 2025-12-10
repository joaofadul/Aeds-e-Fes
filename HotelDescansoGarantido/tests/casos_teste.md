# Casos de Teste

1) Cadastro Cliente
- Entrada: nome "Ana", endereco "Rua A", telefone "999"
- Resultado esperado: cliente cadastrado com codigo 1

2) Cadastro Quarto
- Entrada: numero 101, capacidade 2, valor 100.0
- Resultado esperado: quarto 101 criado, status desocupado

3) Cadastro Estadia
- Pré: cliente codigo 1, quarto 101 desocupado
- Entrada: codigoCliente=1, qtdHospedes=2, entrada=2025-12-20, saida=2025-12-22
- Resultado: estadia criada, quarto 101 marcado ocupado, qtdDiarias=2

4) Baixa Estadia
- Entrada: codigoEstadia gerado
- Resultado: calcula valor (2 * 100.0) = 200.0 e marca quarto desocupado

5) Pontos Fidelidade
- Cliente 1 com 2 diárias => 20 pontos
