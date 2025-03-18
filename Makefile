SRC =	functions.c	parsing.c	pipex.c	split.c main_func.c	get_path.c	init_data.c	exit_code.c	handle_herdoc.c get_next_line.c get_next_line_utils.c
OBJ = $(SRC:.c=.o)
CFLAG = -Wall -Wextra -Werror
RM = rm -f
NAME = pipex

all: $(NAME)

$(NAME): $(OBJ)
	cc $(CFLAG) $(OBJ) -o $(NAME)

%.o: %.c
	cc -I. $(CFLAG) -c $< -o $@

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all