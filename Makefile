NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS = main.c \
        atoi_utils.c \
        bench.c \
        check_tokens.c \
        disorder.c \
        dispatcher.c \
        expand.c \
        medium_sort.c \
        medium_sort2.c \
        parse_flags.c \
        parse_numbers.c \
        stack_check.c \
        stack_ops.c \
        stack_ops2.c \
        stack_ops3.c \
        stack_ops_helpers.c \
        stack_utils.c \
        simple.c \
        complex.c \
        adaptive.c

OBJS = $(SRCS:.c=.o)

INCLUDES = push_swap.h

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c $(INCLUDES)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
