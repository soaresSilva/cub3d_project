# NOME DO EXECUTÁVEL
NAME = cub3d.exe

# COMPILADOR E FLAGS
CC = gcc
CFLAGS = -Wall -Wextra -I./include
LDFLAGS = -lSDL3 -lm

# PASTAS
SRC_DIR = src
OBJ_DIR = obj

# ARQUIVOS FONTE E OBJETOS
SRC = $(SRC_DIR)/main.c $(SRC_DIR)/engine.c $(SRC_DIR)/player.c $(SRC_DIR)/map.c
OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# REGRA PRINCIPAL
all: $(OBJ_DIR) $(NAME)

# CRIA A PASTA DE OBJETOS SE NÃO EXISTIR
$(OBJ_DIR):
	@if not exist $(OBJ_DIR) mkdir $(OBJ_DIR)

# LINKAGEM FINAL
$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(LDFLAGS)

# COMPILAÇÃO DOS ARQUIVOS .c EM .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# LIMPEZA
clean:
	@if exist $(OBJ_DIR) rmdir /s /q $(OBJ_DIR)
	@if exist $(NAME) del /f $(NAME)

re: clean all

.PHONY: all clean re
