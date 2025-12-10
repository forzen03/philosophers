CC = gcc
CFLAGS = -Wall -Wextra -Werror

NAME = philo
SRC = main.c ft_atoi.c parsing.c routines.c actions.c initialize.c monitor_thread.c threads.c actions_utils.c

OBJ = $(SRC:%.c=obj/%.o)
all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

obj/%.o: %.c philo.h
	mkdir -p obj
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf obj

fclean: clean
	rm -f $(NAME)

re : fclean all

.PHONY: all clean fclean re