CC = cc
RM = rm -rf
CFLAGS = -Wall -Werror -Wextra -g
LDFLAGS = -L./libft -lft -lftprintf

NAME = cub3d

# Source files
SRCDIR = src
ARENADIR = arena
SOURCES = $(SRCDIR)/main.c

OBJECTS = $(SOURCES:.c=.o)

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

# Libraries
LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a
LIBFTPRINTF = $(LIBFT_DIR)/libftprintf.a

# Build rules
all: $(NAME)

$(NAME): $(LIBFT) $(LIBFTPRINTF) $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -I$(LIBFT_DIR) -I$(ARENADIR) -c $< -o $@

$(LIBFT):
	make -C $(LIBFT_DIR)

clean:
	$(RM) $(OBJECTS)
	make -C $(LIBFT_DIR) clean

fclean: clean
	$(RM) $(NAME)
	make -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
