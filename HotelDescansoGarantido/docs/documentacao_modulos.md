# Documentação dos Módulos

## cliente.h / cliente.c
- cadastrarCliente(): gera codigo automaticamente e salva em data/clientes.bin
- buscarClientePorCodigo(int): busca cliente e retorna ponteiro heap (deve dar free)
- listarClientes(): imprime todos os clientes

## funcionario.h / funcionario.c
- cadastrarFuncionario(): gera codigo e salva data/funcionarios.bin
- buscarFuncionarioPorCodigo / Nome
- listarFuncionarios()

## quarto.h / quarto.c
- cadastrarQuarto(): checa duplicidade por número
- buscarQuartoDisponivel(): encontra quarto com capacidade e sem conflito de estadia
- atualizarStatusQuarto(): altera estado ocupação

## estadia.h / estadia.c
- cadastrarEstadia(): valida Cliente e busca quarto disponível; atualiza status do quarto
- baixarEstadia(codigo): finaliza estadia, calcula valor e libera quarto
- calcularPontosFidelidade(codigoCliente): soma 10 pontos por diária

## utils.c
- diffDias(dataInicio, dataFim): calcula dias entre datas (YYYY-MM-DD)
- validarDataFormato()
