NAME = snake
CC = g++
SRC = snake.cpp game.cpp apple.cpp main.cpp
FLAGS = -Wall -Wextra -Werror -ggdb3 -lSDL2 -lGLEW -lGL -std=c++2a -fsanitize=address

all: $(NAME)

$(NAME): $(SRC)
	@$(CC) $(FLAGS) -o $(NAME) $(SRC)

clean:
	@echo "Cleaning"

fclean: clean
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
