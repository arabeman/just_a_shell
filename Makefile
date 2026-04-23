# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nrabarij <nrabarij@student.42antanana>     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/07/18 19:08:25 by nrabarij          #+#    #+#              #
#    Updated: 2024/11/01 12:23:15 by nrabarij         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# program name *************************************************************** #

NAME			=	minishell

# common ********************************************************************* #

NAME_COL		=	\033[1;34m

RESET			=	\033[0m

CC				=	cc

CFLAG			=	-Wall -Wextra -Werror

LOGFILES		=	$(shell ls -a | grep ".mshlog")

# root directories *********************************************************** #

DIRSRC			=	src

DIRBIN			=	bin

DIRLIB			=	lib

DIROBJ			=	tmp

DIRLIBFT		=	libft

DIRASSET		=	assets

DIRLOCALE		=	locale

DIRDATA			=	data

DIRENV			=	env

DIRPARSE		=	parse

DIR_COMMAND		=	command

DIRBUILTIN		=	builtin

# main file ****************************************************************** #

MAIN			=	$(DIRSRC)/minishell.c

# libraries ****************************************************************** #

LIB_NAME		=	libmsh.a

LIB				=	$(DIRLIB)/$(LIB_NAME)

LIBFT			=	$(DIRLIBFT)/libft.a

# src/assets ***************************************************************** #

SRC_ASSET		=	\
					free_minishell.c \
					global_string.c \
					init_minishell.c \

SRCS_ASSET		=	$(addprefix $(DIRASSET)/, $(SRC_ASSET))

# src/builtin **************************************************************** #

SRC_BUILTIN		=	\
					b_cd.c \
					b_echo.c \
					b_env.c \
					b_exit.c \
					b_export.c \
					b_pwd.c \
					b_unset.c \
					exec_builtin.c \

SRCS_BUILTIN	=	$(addprefix $(DIRBUILTIN)/, $(SRC_BUILTIN))

# src/command *************************************************************** #

DIR_COMMAND		=	command

SRC_COMMAND		=	\
					cmd_table.c \
					command.c \
					number_of_cmd.c \
					redirection.c \

SRCS_COMMAND	=	$(addprefix $(DIR_COMMAND)/, $(SRC_COMMAND))

# src/data ******************************************************************* #

SRC_DATA		=	\
					data.c \

SRCS_DATA		=	$(addprefix $(DIRDATA)/, $(SRC_DATA))

# src/env ******************************************************************** #

SRC_ENV			=	\
					char_array_env.c \
					env.c \
					ft_setenv.c \
					global_env_list.c \

SRCS_ENV		=	$(addprefix $(DIRENV)/, $(SRC_ENV))

# src/execute **************************************************************** #

DIR_EXECUTE		=	execute

SRC_EXECUTE		=	\
					access_exec.c \
					exec_cmd.c \
					execute.c \
					pipe.c \
					std.c \

SRCS_EXECUTE	=	$(addprefix $(DIR_EXECUTE)/, $(SRC_EXECUTE))

# src/heredoc **************************************************************** #

DIR_HEREDOC		=	heredoc

SRC_HEREDOC		=	\
					expand_heredoc_input.c \
					get_file_content.c \
					handle_heredoc.c \
					heredoc_file.c \
					remove_quotes.c \

SRCS_HEREDOC	=	$(addprefix $(DIR_HEREDOC)/, $(SRC_HEREDOC))

# src/locale ***************************************************************** #

SRC_LOCALE		=	\
					ms_getshlvl.c \

SRCS_LOCALE		=	$(addprefix $(DIRLOCALE)/, $(SRC_LOCALE))

# src/parse ****************************************************************** #

DIR_EXPAND		=	expand_token

SRC_EXPAND		=	\
					expand_token.c \
					expanded_length.c \
					expanded_token.c \
					split_token.c \
					valid_var_char.c \

SRCS_EXPAND		=	$(addprefix $(DIR_EXPAND)/, $(SRC_EXPAND))

DIR_SPLIT		=	ms_split

SRC_SPLIT		=	\
					check_token.c \
					ms_split.c \
					realloc_and_join.c \
					second_prompt.c \
					token.c \

SRCS_SPLIT		=	$(addprefix $(DIR_SPLIT)/, $(SRC_SPLIT))

SRC_PARSE		=	\
					$(SRCS_EXPAND) \
					$(SRCS_SPLIT) \
					parse.c \

SRCS_PARSE		=	$(addprefix $(DIRPARSE)/, $(SRC_PARSE))

# src/redirection ************************************************************ #

DIR_REDIR		=	redirection

SRC_REDIR		=	\
					dup_redir.c \

SRCS_REDIR		=	$(addprefix $(DIR_REDIR)/, $(SRC_REDIR))

# src/signal **************************************************************** #

DIR_SIGNAL		=	signal

SRC_SIGNAL		=	\
					during_command_signal.c \
					global_bool.c \
					heredoc_signal.c \
					second_prompt_signal.c \
					signal.c \
					toggle_echoctl.c \

SRCS_SIGNAL		=	$(addprefix $(DIR_SIGNAL)/, $(SRC_SIGNAL))

# all source files *********************************************************** #

SRC				=	\
					$(SRCS_ASSET) \
					$(SRCS_BUILTIN) \
					$(SRCS_COMMAND) \
					$(SRCS_DATA) \
					$(SRCS_ENV) \
					$(SRCS_EXECUTE) \
					$(SRCS_HEREDOC) \
					$(SRCS_LOCALE) \
					$(SRCS_PARSE) \
					$(SRCS_REDIR) \
					$(SRCS_SIGNAL) \

SRCS			=	$(addprefix $(DIRSRC)/, $(SRC))

OBJ				=	$(SRC:%.c=%.o)

OBJS			=	$(addprefix $(DIROBJ)/, $(OBJ))

LINK			=	-L $(DIRLIB) -lmsh

# compilation **************************************************************** #

define COMPILATION
	@TT_FILE=$(shell ls $(SRCS) 2>/dev/null | wc -l); \
	CP_FILE=$(shell ls $(OBJS) 2>/dev/null | wc -l); \
	PERC_COMPILED=$$(((CP_FILE * 100) / (TT_FILE - 1))); \
	if [ "$$PERC_COMPILED" -eq 100 ]; then printf \
	"\r\e[K[\e[1;32m%d%%\e[0m] -> $(LIB_NAME) object files created.\n\e[0m" \
	$$PERC_COMPILED; else printf \
	"\r\e[K[%d%%] -> $(CC) $(CFLAG) -c $< -o $@" $$PERC_COMPILED; fi
endef

# rules ********************************************************************** #

VG_SUPP_FILE	=	supp.supp
VG_ULIB_FILE	=	*libreadline.so*

$(NAME)			:	$(MAIN) $(LIB) $(VG_SUPP_FILE)
					@$(CC) $(CFLAG) $(MAIN) $(LINK) -o $(NAME) -lreadline
					@echo "$(CC) $(CFLAG) $(MAIN) $(LINK) -o $(NAME)"

$(LIB)			:	$(OBJS) $(LIBFT)
					@mkdir -p $(DIRLIB)
					@cp $(LIBFT) $(LIB)
					@ar rcs $(LIB) $(OBJS)
					@printf "$(LIB_NAME) created.\n"

$(LIBFT)		:
					@make --no-print-directory -C $(DIRLIBFT) all

$(DIROBJ)/%.o	:	$(DIRSRC)/%.c
					@mkdir -p $(@D)
					@$(CC) $(CFLAG) -c $< -o $@
					$(COMPILATION)

$(VG_SUPP_FILE)	:
					@echo "{" > $(VG_SUPP_FILE)
					@echo "	<suppress readline library leak>" >> $(VG_SUPP_FILE)
					@echo "	Memcheck:Leak" >> $(VG_SUPP_FILE)
					@echo "	match-leak-kinds: reachable" >> $(VG_SUPP_FILE)
					@echo "	..." >> $(VG_SUPP_FILE)
					@echo "	obj:$(VG_ULIB_FILE)" >> $(VG_SUPP_FILE)
					@echo "	..." >> $(VG_SUPP_FILE)
					@echo "}" >> $(VG_SUPP_FILE)
					@echo "{" >> $(VG_SUPP_FILE)
					@echo "	<suppress binary leak>" >> $(VG_SUPP_FILE)
					@echo "	Memcheck:Leak" >> $(VG_SUPP_FILE)
					@echo "	match-leak-kinds: reachable" >> $(VG_SUPP_FILE)
					@echo "	..." >> $(VG_SUPP_FILE)
					@echo "	obj:*/bin/*" >> $(VG_SUPP_FILE)
					@echo "	..." >> $(VG_SUPP_FILE)
					@echo "}" >> $(VG_SUPP_FILE)

all				:	$(NAME)

lib				:	$(LIB)

tmp				:	$(OBJS)

clean			:
					@make --no-print-directory -C $(DIRLIBFT) clean
					@rm -rf $(DIROBJ)
					@echo "$(NAME) -> temporary files [\e[1;31mdeleted\e[0m]."

fclean			:
					@make --no-print-directory -C $(DIRLIBFT) fclean
					@rm -rf $(DIROBJ)
					@rm -rf $(DIRLIB)
					@rm -f $(NAME)
					@rm -f $(LOGFILES)
					@rm -f $(VG_SUPP_FILE)
					@echo "$(NAME) -> all created files [\e[1;31mdeleted\e[0m]."

re				:	fclean all

run				:	re
					@./$(NAME)

VGFLAG1			=	--leak-check=full --show-leak-kinds=all --track-origins=yes
VGFLAG2			=	--track-fds=yes --trace-children=no
VGFLAGSUPP		=	--suppressions=$(VG_SUPP_FILE) -s

leak			:	re
					valgrind $(VGFLAG1) $(VGFLAG2) $(VGFLAGSUPP) ./$(NAME)

.PHONY			:	all clean fclean re lib tmp run leak
