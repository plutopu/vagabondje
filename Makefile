NAME = Vagabondje

CFLAGS = -Wall -Wextra -Werror

LIBMLX = ./lib/MLX42
LIBFT = ./lib/libft/libft.a

HEADERS = -I ./include -I $(LIBMLX)/include/MLX42 -I ./lib/libft/include

SRCS = src/action.c src/diditdo.c src/main.c src/mapchecker.c \
src/mapchecker_utils.c src/mapdrawer.c src/movement.c src/parser.c \
src/solvability.c src/texturesloader.c src/windowhandler.c

OBJS = ${SRCS:.c=.o}


UNAME_S = $(shell uname -s)
ifeq ($(UNAME_S), Linux)
	CC = cc
	MLX = $(LIBMLX)/build/libmlx42.a -ldl -lglfw -pthread -lm
else ifeq ($(UNAME_S), Darwin)
	CC = gcc
	MLX = $(LIBMLX)/build/libmlx42.a -Iinclude -lglfw -L"/Users/$(USER)/.brew/lib" \
	-framework Cocoa -framework OpenGL -framework IOKit
endif

all: libmlx $(NAME)

libmlx:
	cmake $(LIBMLX) -B $(LIBMLX)/build && make -C $(LIBMLX)/build -j4

%.o: %.c
	$(CC) $(CFLAGS) -o $@ -c $< $(HEADERS) && printf "Compiling: $(notdir $<)"

$(NAME) : $(OBJS) $(LIBFT)
	$(CC) $(OBJS) $(MLX) $(LIBFT) $(HEADERS) -o $(NAME)

$(LIBFT):
	make -C lib/libft

clean:
	rm -rf $(OBJS)
	rm -rf $(LIBMLX)/build
	rm -rf $(LIBFT)
	make clean -C lib/libft

fclean: clean
	rm -rf $(NAME)

re: clean all

.PHONY: all clean fclean re libmlx