CC = cc
CFLAGS = -Wall -Wextra -Werror
NAME = push_swap
SOURCES = main.c \
		ft_disorder.c \
		push_operations.c \
		reverse_rotate_operations.c \
		rotate_operations.c \
		stack_to_list.c \
		swap_operations.c \
		simple_algo.c \
		complex_algo.c \
		medium_algo.c \
		bench.c \
		bench2.c \
		ft_atoi.c \
		small_sort.c \

OBJECTS = $(SOURCES:.c=.o)
PRINTF_DIR = ft_Printf/
PRINTF_LIB = $(PRINTF_DIR)libftprintf.a
HEADERS = push_swap.h \
		$(PRINTF_DIR)ft_printf.h \
		$(PRINTF_DIR)Libft/libft.h

all: $(NAME)

$(NAME): $(OBJECTS) $(PRINTF_LIB)
	$(CC) $(CFLAGS) $(OBJECTS) $(PRINTF_LIB) -o $(NAME)

$(PRINTF_LIB): FORCE
	$(MAKE) -C $(PRINTF_DIR)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS)
	$(MAKE) -C $(PRINTF_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(PRINTF_DIR) fclean

re: fclean
	$(MAKE) all

FORCE :

.PHONY: all clean fclean re FORCE
