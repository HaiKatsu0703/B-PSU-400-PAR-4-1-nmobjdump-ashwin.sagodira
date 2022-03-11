##
## EPITECH PROJECT, 2022
## Epitech [WSL: Ubuntu]
## File description:
## Makefile
##

SRC	=	src/main.c

SRC2 = src/objdump.c

OBJ = $(SRC:.c=.o) 

OBJ2 = $(SRC2:.c=.o)

CFLAGS += -Werror -Wextra -I./include -g

NAME = my_nm

NAME2 = my_objdump

$(NAME):	$(OBJ) $(OBJ2)
		gcc -o $(NAME) $(OBJ) $(CFLAGS)
		gcc -o $(NAME2) $(OBJ2) $(CFLAGS)

all:	$(NAME)

clean:
	rm -f $(OBJ)
	rm -f $(OBJ2)

fclean: clean
	rm -f $(NAME)
	rm -f $(NAME2)

re:	fclean all

.PHONY: all clean fclean re