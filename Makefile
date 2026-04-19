NAME = minishell
CC = cc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f
LDFLAGS = -lreadline

SRCS = parsing/main.c libft/libft.c parsing/lexical_analysis.c parsing/lexical_helpers.c parsing/list.c parsing/syntax_error.c \
		parsing/error_helpers.c parsing/quotes.c parsing/normal_quote.c parsing/expand.c \
		parsing/parsing.c parsing/garbage.c \
		parsing/parsing_helpers1.c parsing/parsing_helpers2.c \
		parsing/syntax_error2.c parsing/herdoc.c parsing/syntax_error3.c \
		parsing/list2.c parsing/expand_helpers.c parsing/herdoc_helpers.c \
		parsing/lexical_helpers2.c parsing/lexical_helpers3.c parsing/lexical_helpers4.c \
		parsing/env.c parsing/parsing_helpers3.c \
		./builtin/cd.c ./builtin/echo.c ./builtin/env.c ./builtin/exit.c ./builtin/export.c \
		./builtin/pwd.c ./builtin/unset.c ./builtin/export0.c ./env_pack/env.c \
		./env_pack/env1.c ./exec/exec.c ./exec/exec01.c ./exec/exec2.c ./exec/exec3.c \
		./exec/exec4.c exec/exec5.c  ./libft/ft_split.c ./libft/libft_aghlimi.c \
		./libft/libft1.c ./libft/libft_aghlimi1.c \

OBJS = $(SRCS:.c=.o)

all: $(NAME) clean

$(NAME): $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -Iinclude -c $< -o $@
	
clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: bonus all clean fclean re
.SECONDARY:$(OBJS)
