NAME = vyl
CC = gcc
CFLAGS = -Wall -Wextra -Werror -g3

SRC_FOLDER = src/
OBJ_FOLDER = obj/

SRCS = main.c
OBJS = $(SRCS:%.c=%.o)


$(NAME): $(OBJS)
	gcc $(CFLAGS) $(OBJS) -o vyl

all: $(NAME)

clean:
	-rm $(OBJS)

fclean : clean
	-rm $(NAME)

re: fclean all

.PHONY: all clean fclean re