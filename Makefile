# NOME DO EXECUTÁVEL
NAME = cub3d.exe

# COMPILADOR
CC = gcc

# SDL3 via pkg-config (obrigatório)
CFLAGS = -Wall -Wextra -I./include $(shell pkg-config --cflags sdl3)
LDFLAGS = $(shell pkg-config --libs sdl3)

# PASTAS
SRC_DIR = src
OBJ_DIR = obj

# ARQUIVOS FONTE E OBJETOS
SRC = main.c engine.c player.c map.c
OBJ = $(SRC:%.c=$(OBJ_DIR)/%.o)

# REGRA PRINCIPAL
all: $(OBJ_DIR) $(NAME)

# CRIA A PASTA DE OBJETOS
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# LINKAGEM FINAL
$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(LDFLAGS)

# COMPILAÇÃO DOS ARQUIVOS .c EM .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# LIMPEZA
clean:
	rm -rf $(OBJ_DIR) $(NAME)

re: clean all

.PHONY: all clean re