NAME = push_swap

CC = cc
CFLAGS = -Wall -Werror -Wextra

SRCS = main.c \
	   options.c \
	   bench.c \
	   simple_sort.c \
	   medium_sort.c \
	   complex_sort.c \
	   utils.c \
	   parsing.c \
	   validation.c \
	   stack_init.c \
	   ops_utils.c \
	   push.c \
	   swap.c \
	   rotate.c \
	   reverse_rotate.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all

.PHONY: all clean fclean re
