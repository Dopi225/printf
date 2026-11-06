CC = cc
CFLAGS = -Wall -Wextra -Werror -g
NAME = libftprintf.a

SOURCES = \
main.c\
ft_printf_utils.c\
ft_printf.c\




OBJECTS = $(SOURCES:.c=.o)

all: $(NAME)

bonus: all

$(NAME): $(OBJECTS)
	ar rcs $(NAME) $(OBJECTS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re bonus
