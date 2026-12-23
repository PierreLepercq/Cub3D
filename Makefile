# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: plepercq <plepercq@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/10/08 16:18:19 by plepercq          #+#    #+#              #
#    Updated: 2026/12/23 16:54:50 by plepercq         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

#	Set of ANSI/VT100 color codes
_END	= \x1b[0m
_BOLD	= \x1b[1m
_UNDER	= \x1b[4m
_REV	= \x1b[7m
_GREY	= \x1b[30m
_RED	= \x1b[31m
_GREEN	= \x1b[32m
_YELLOW	= \x1b[33m
_BLUE	= \x1b[34m
_PURPLE	= \x1b[35m
_CYAN	= \x1b[36m
_WHITE	= \x1b[37m

#	Program variables
NAME 		= cub3D
CC			= gcc
CFLAGS		= -Wall -Wextra -Werror -std=gnu17

DIR_SRC		= src
DIR_OBJ		= obj
DIR_INC		= include

SRCS		= $(shell find $(DIR_SRC) -name '*.c')
OBJS		= $(patsubst $(DIR_SRC)%.c, $(DIR_OBJ)%.o, $(SRCS))
INCS 		= -I $(DIR_INC) -I $(MLX_DIR)
LINKS		= $(MLX_FLAGS) -lm

MLX_DIR     = minilibx-linux
MLX_URL     = https://github.com/42paris/minilibx-linux.git
MLX_FLAGS   = -L$(MLX_DIR) -lmlx -lX11 -lXext

CMD_TEST	= ./$(NAME) ./themes/doom.cub
LOG_FILE	= logs

UNIT_TEST	= unitbin
CMD_UNIT	= ./$(UNIT_TEST)


#	Rules
all: $(MLX_DIR) $(NAME)
	$(CC) $(CFLAGS) $(INCS) -o $(NAME) $(OBJS) $(LINKS)
	@echo -e "- ${_CYAN}link ${_WHITE}: ${_GREEN}OK${_END}\n"
	@echo -e "> ${_GREEN}Program name ${_WHITE}: ${_BOLD}$(NAME)${_END}\n"

clean:
	@$(RM) -vf $(OBJS)
	@echo -e "- ${_GREEN}Clean${_END}\n"

fclean:
	@$(RM) -vf $(NAME) $(UNIT_TEST) $(LOG_FILE)
	@$(RM) -vf $(OBJS)
	@$(RM) -vdrf $(DIR_OBJ)
	# @$(RM) -vrf $(MLX_DIR)
	@echo -e "- ${_GREEN}Full clean${_END}\n"

re: fclean all

good: re clean

test: fclean $(NAME)
	$(CC) $(CFLAGS) -g $(INCS) -o $(NAME) $(OBJS) $(LINKS)
	@echo -e "- ${_CYAN}link ${_WHITE}: ${_GREEN}OK${_END}\n"
	@echo -e "> ${_GREEN}Program name ${_WHITE}: ${_BOLD}$(NAME)${_END}\n"
	@echo -e "- ${_BOLD}${_PURPLE}Test ${_END}: $(CMD_TEST)"
	# @$(RM) -f vgcore.*
	# @valgrind -q $(CMD_TEST) 2>&1 | tee $(LOG_FILE)
	$(CMD_TEST)

unit: $(MLX_DIR) $(NAME) 
	$(CC) tests/main.c $(CFLAGS) -g $(INCS) -o $(UNIT_TEST) $(filter-out $(DIR_OBJ)/main.o, $(OBJS)) $(LINKS)
	@echo -e "- ${_CYAN}link ${_WHITE}: ${_GREEN}OK${_END}\n"
	@echo -e "> ${_GREEN}Program name ${_WHITE}: ${_BOLD}$(UNIT_TEST)${_END}\n"
	@echo -e "- ${_BOLD}${_PURPLE}Unit test ${_END}: $(CMD_UNIT)"
	@$(RM) -f vgcore.*
	@valgrind -q $(CMD_UNIT) 2>&1 | tee $(LOG_FILE)
	$(CMD_UNIT)

$(NAME): $(OBJS)
	@echo -e "- ${_CYAN}compilation and assembly ${_WHITE}: ${_GREEN}OK${_END}\n"

$(MLX_DIR):
	git clone $(MLX_URL) $(MLX_DIR)
	make -C $(MLX_DIR)

$(DIR_OBJ)/%.o: $(DIR_SRC)/%.c
	@mkdir -vp $(dir $@)
	$(CC) $(CFLAGS) $(INCS) -c $^ -o $@

.PHONY: all clean fclean re good unit
