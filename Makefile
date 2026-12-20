# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jamsilva <jamsilva@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/19 21:26:47 by jamsilva          #+#    #+#              #
#    Updated: 2026/12/19 21:29:12 by jamsilva         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = codexion

CC    = cc
CFLAGS = -Wall -Wextra -Werror -pthread -I$(INC_DIR)
RM    = rm -rf

SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj

NAMES   = main init time routine dongles \
          scheduler_fifo scheduler_edf monitor utils

SRCS    = $(NAMES:%=$(SRC_DIR)/%.c)
OBJS    = $(NAMES:%=$(OBJ_DIR)/%.o)

GREEN = \033[0;32m
YELLOW = \033[0;33m
RESET = \033[0m

all: $(NAME)

# linkando o binario executavel
$(NAME): $(OBJS)
	@$(CC)	$(CFLAGS) $(OBJS) -o $(NAME)
	@echo "$(GREEN)[OK] Executável $(NAME) compilado com sucesso!$(RESET)"
# Aqui compila os arquivos objetos

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(INC_DIR)/codexion.h Makefile
		@mkdir -p $(OBJ_DIR)
		@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@$(RM) $(OBJ_DIR)
	@echo "$(YELLOW) [CLEAN] Arquivos objetos removidos. $(RESET)"

fclean: clean
	@$(RM) $(NAME)
	@echo "$(YELLOW) [FCLEAN] Executável $(NAME) removido. $(RESET)"

re: fclean all


#Esse é o alvo utiliário pra checagem de DATA RACES exigida pelo subject
thread: CFLAGS += -fsabitive=thread -h
thread: re
		@echo "$(YELLOW) [INFO] Compilado com -fsanitize=thread para testes de concorrência. $(RESET)"

.PHONY: all clean fclean re thread
