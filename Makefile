##
## EPITECH PROJECT, 2022
## Epitech [WSL: Ubuntu]
## File description:
## Makefile
##

SRC	=	main.c

OBJ = $(SRC:.c=.o)

CFLAGS += -Werror -Wextra -I./include -g

LIB	=	-L./lib/my -lmy

NAME = libmy_malloc.so

NAME_EXEC = my_malloc

$(NAME):	$(OBJ)
		gcc -shared -fPIC -o $(NAME) $(SRC) $(CFLAGS)

all:	$(NAME)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

exe:
	rm -f $(NAME_EXEC)
	gcc -L./ -o $(NAME_EXEC) src/main.c -l$(NAME_EXEC) -ldl -g $(CFLAGS)

malloc:
	rm -f $(NAME_EXEC)
	gcc -L./ -o $(NAME_EXEC) test_malloc_free.c -l$(NAME_EXEC) -ldl -g $(CFLAGS)

fclean_bis: fclean
	rm -f $(NAME_EXEC)

re:	fclean all

.PHONY: all clean fclean re