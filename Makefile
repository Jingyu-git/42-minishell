NAME = minishell
CC = cc
CFLAGS += -Wall -Wextra -Werror -I include -I libft
LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a
LDFLAGS = -L $(LIBFT_DIR) -lft -lreadline

# for macOS
UNAME := $(shell uname)
ifeq ($(UNAME), Darwin)
	CFLAGS += -I $(shell brew --prefix readline)/include
	LDFLAGS += -L $(shell brew --prefix readline)/lib
endif

SRC_MAIN = src/main.c
SRC_LEXER = src/lexer/handle.c src/lexer/lexer.c src/lexer/token.c
SRC_PARSER = src/parser/cmd.c src/parser/parser.c src/parser/parser_part.c
SRC_EXPANDER = src/expander/expander_var.c src/expander/expander.c src/expander/expander_part.c
SRC_EXECUTOR = src/executor/executor.c src/executor/free_tools.c src/executor/get_path.c src/executor/apply_redirection.c src/executor/execute_pipeline.c src/executor/execute_child_process.c
SRC_BUILTINS = src/builtins/builtins.c src/builtins/builtin_part.c src/builtins/builtin_export.c src/builtins/builtin_exit.c src/builtins/builtin_outil.c
SRC_ENV = src/env/env.c src/env/env_outil.c src/env/env_array.c src/env/env_shlvl.c
SRC_UTILS = src/utils/syntax_checker.c
SRC_HEREDOC = src/heredoc/heredoc.c src/heredoc/heredoc_part.c
SRC_SIGNALS = src/signal/signal.c

SOURCES = $(SRC_MAIN) $(SRC_LEXER) $(SRC_PARSER) $(SRC_EXPANDER) $(SRC_EXECUTOR) $(SRC_BUILTINS) $(SRC_ENV) $(SRC_SIGNALS) $(SRC_UTILS) $(SRC_HEREDOC)
OBJECTS = $(SOURCES:.c=.o)

all: $(NAME)

$(NAME): $(LIBFT) $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) $(LDFLAGS) -o $(NAME)

$(OBJECTS): | $(LIBFT)

$(LIBFT): FORCE
	$(MAKE) -C $(LIBFT_DIR)

FORCE:

clean:
	rm -f $(OBJECTS)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re FORCE
