# Compilador
CC = gcc

# Flags de compilação
CFLAGS = -Wall -Wextra -std=c11 -Iinclude

# Diretórios
SRC_DIR = src
INC_DIR = include
BIN = hotel

# Arquivos fonte
SRCS = $(SRC_DIR)/main.c \
       $(SRC_DIR)/menu.c \
       $(SRC_DIR)/cliente.c \
       $(SRC_DIR)/funcionario.c \
       $(SRC_DIR)/quarto.c \
       $(SRC_DIR)/estadia.c \
       $(SRC_DIR)/utils.c

# Objetos
OBJS = $(SRCS:.c=.o)

# Regra padrão
all: $(BIN)

# Linkagem final
$(BIN): $(OBJS)
	$(CC) $(OBJS) -o $(BIN)

# Regra para criar objetos
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Limpar objetos
clean:
	rm -f $(SRC_DIR)/*.o

# Limpar tudo
distclean: clean
	rm -f $(BIN)

# Executar após compilar
run: all
	./$(BIN)
