NAME	= minishell
CC 		= cc
CFLAGS	= -Wall -Werror -Wextra -ggdb
LDLIBS += -lreadline

ifeq ($(shell uname -s),Darwin)
READLINE_PREFIX ?= $(firstword $(wildcard /opt/homebrew/opt/readline /usr/local/opt/readline))
ifneq ($(READLINE_PREFIX),)
CPPFLAGS += -I$(READLINE_PREFIX)/include
LDFLAGS += -L$(READLINE_PREFIX)/lib
endif
endif

SRCS_PATH	= src
VARS_PATH	= $(SRCS_PATH)/vars
UTILS_PATH	= $(SRCS_PATH)/utils
INIT_PATH	= $(SRCS_PATH)/init
LEXER_PATH	= $(SRCS_PATH)/lexer
EXPANDER_PATH= $(SRCS_PATH)/expander
PARSER_PATH	= $(SRCS_PATH)/parser
EXECUTOR_PATH= $(SRCS_PATH)/executor
BUILTIN_PATH= $(EXECUTOR_PATH)/builtins
INCLUDE_PATH= includes
OBJ_DIR		= obj

LIBFT_DIR	= ../libft
PRINTF_DIR	= libs/ft_printf

SRCS 		= $(SRCS_PATH)/main.c \
				$(UTILS_PATH)/cleaner.c $(UTILS_PATH)/utils.c $(UTILS_PATH)/utils2.c $(UTILS_PATH)/destroyer.c\
				$(INIT_PATH)/init_minis.c $(INIT_PATH)/init_env.c $(INIT_PATH)/init_env_aux.c $(INIT_PATH)/history.c $(INIT_PATH)/init_parser.c\
				$(LEXER_PATH)/input.c $(LEXER_PATH)/lexer.c $(LEXER_PATH)/lexer_utils.c $(LEXER_PATH)/lexer_create.c \
				$(LEXER_PATH)/lexer_create_aux.c $(LEXER_PATH)/lexer_checks.c \
				$(EXPANDER_PATH)/expander.c $(EXPANDER_PATH)/expander_utils.c $(EXPANDER_PATH)/expander_quotes.c $(EXPANDER_PATH)/expander_escapes.c \
				$(PARSER_PATH)/parser.c $(PARSER_PATH)/parser_utils.c $(PARSER_PATH)/parser_redir.c $(PARSER_PATH)/parser_error.c \
				$(PARSER_PATH)/parser_cmd.c $(PARSER_PATH)/parser_parenthesis.c \
				$(EXECUTOR_PATH)/executor.c $(EXECUTOR_PATH)/exec_utils.c $(EXECUTOR_PATH)/exec_cmd.c $(EXECUTOR_PATH)/exec_redir.c \
				$(EXECUTOR_PATH)/exec_pipe.c $(EXECUTOR_PATH)/exec_path.c $(EXECUTOR_PATH)/heredoc.c $(EXECUTOR_PATH)/heredoc_utils.c\
				$(BUILTIN_PATH)/builtin.c $(BUILTIN_PATH)/b_cd.c $(BUILTIN_PATH)/b_cd_utils.c  $(BUILTIN_PATH)/b_vars.c \
				$(BUILTIN_PATH)/b_env.c $(BUILTIN_PATH)/b_exit.c $(BUILTIN_PATH)/b_export.c  $(BUILTIN_PATH)/b_export_utils.c \
				src/vars/gnl/get_next_line.c src/vars/gnl/get_next_line_utils.c \
				$(VARS_PATH)/signals.c $(VARS_PATH)/glob.c \


OBJS 		= $(SRCS:$(SRCS_PATH)/%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): libraries $(OBJS)
	@$(CC) $(CFLAGS) $(LDFLAGS) -o $(NAME) $(OBJS) \
	-L$(LIBFT_DIR) -L$(PRINTF_DIR) -lftprintf -lft $(LDLIBS)
	@echo " /***"
	@echo " *    ░▒▓██████████████▓▒░  ░▒▓█▓▒░ ░▒▓███████▓▒░  ░▒▓█▓▒░  ░▒▓██████▓▒░   ░▒▓███████▓▒░  ░▒▓██████▓▒░  ░▒▓████████▓▒░ ░▒▓█▓▒░        ░▒▓█▓▒░"
	@echo " *    ░▒▓█▓▒░░▒▓█▓▒░░▒▓█▓▒░ ░▒▓█▓▒░ ░▒▓█▓▒░░▒▓█▓▒░ ░▒▓█▓▒░ ░▒▓█▓▒░░▒▓█▓▒░ ░▒▓█▓▒░        ░▒▓█▓▒░░▒▓█▓▒░ ░▒▓█▓▒░        ░▒▓█▓▒░        ░▒▓█▓▒░"
	@echo " *    ░▒▓█▓▒░░▒▓█▓▒░░▒▓█▓▒░ ░▒▓█▓▒░ ░▒▓█▓▒░░▒▓█▓▒░ ░▒▓█▓▒░ ░▒▓█▓▒░░▒▓█▓▒░ ░▒▓█▓▒░        ░▒▓█▓▒░        ░▒▓█▓▒░        ░▒▓█▓▒░        ░▒▓█▓▒░"
	@echo " *    ░▒▓█▓▒░░▒▓█▓▒░░▒▓█▓▒░ ░▒▓█▓▒░ ░▒▓█▓▒░░▒▓█▓▒░ ░▒▓█▓▒░ ░▒▓████████▓▒░  ░▒▓██████▓▒░  ░▒▓█▓▒░        ░▒▓██████▓▒░   ░▒▓█▓▒░        ░▒▓█▓▒░"
	@echo " *    ░▒▓█▓▒░░▒▓█▓▒░░▒▓█▓▒░ ░▒▓█▓▒░ ░▒▓█▓▒░░▒▓█▓▒░ ░▒▓█▓▒░ ░▒▓█▓▒░░▒▓█▓▒░        ░▒▓█▓▒░ ░▒▓█▓▒░        ░▒▓█▓▒░        ░▒▓█▓▒░        ░▒▓█▓▒░"
	@echo " *    ░▒▓█▓▒░░▒▓█▓▒░░▒▓█▓▒░ ░▒▓█▓▒░ ░▒▓█▓▒░░▒▓█▓▒░ ░▒▓█▓▒░ ░▒▓█▓▒░░▒▓█▓▒░        ░▒▓█▓▒░ ░▒▓█▓▒░░▒▓█▓▒░ ░▒▓█▓▒░        ░▒▓█▓▒░        ░▒▓█▓▒░"
	@echo " *    ░▒▓█▓▒░░▒▓█▓▒░░▒▓█▓▒░ ░▒▓█▓▒░ ░▒▓█▓▒░░▒▓█▓▒░ ░▒▓█▓▒░ ░▒▓█▓▒░░▒▓█▓▒░ ░▒▓███████▓▒░   ░▒▓██████▓▒░  ░▒▓████████▓▒░ ░▒▓████████▓▒░ ░▒▓████████▓▒░"
	@echo " *                                                                                                                                                   "
	@echo " *                                                                                                                                                   "
	@echo " ***/ by mmasitto && ldi-fior				Have fun!"

$(OBJ_DIR)/%.o: $(SRCS_PATH)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CPPFLAGS) $(CFLAGS) -I $(INCLUDE_PATH) -c $< -o $@

clean:
	@rm -rf $(OBJ_DIR)

fclean: clean
	@rm -f $(NAME)
	@echo "All clear"

re: fclean all

norminette:
	norminette $(SRCS_PATH) $(INCLUDE_PATH)

libraries:
	$(MAKE) -C $(LIBFT_DIR) all
	$(MAKE) -C $(LIBFT_DIR) bonus
	$(MAKE) -C $(PRINTF_DIR) all

valgrind: all
	@valgrind --leak-check=full --show-leak-kinds=all -s --track-origins=yes --suppressions=.ignore_readline_leaks.supp --child-silent-after-fork=yes ./$(NAME)

.PHONY: all clean fclean re norminette libraries valgrind
