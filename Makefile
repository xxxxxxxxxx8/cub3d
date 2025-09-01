CC = cc
RM = rm -rf
CFLAGS = -Wall -Werror -Wextra -g
LDFLAGS = -L./libft -lft

NAME = cub3d

# Source files
SRCDIR = src
ARENADIR = arena
SOURCES = $(SRCDIR)/main.c \
		  $(SRCDIR)/cub3d_utils.c \
		  $(SRCDIR)/parse_config.c \
		  $(SRCDIR)/map_parsing.c \
		  $(SRCDIR)/map_utils.c \
		  $(SRCDIR)/map_validation_core.c \
		  $(SRCDIR)/map_borders.c \
		  $(SRCDIR)/utils_extra.c \
		  $(SRCDIR)/utils/check_error.c \
		  $(ARENADIR)/arena_init.c \
		  $(ARENADIR)/arena_mem.c \
		  $(ARENADIR)/arena_state.c

OBJECTS = $(SOURCES:.c=.o)

# Libraries
LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

# Libraries
LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

# Build rules
all: $(NAME)

$(NAME): $(LIBFT) $(OBJECTS)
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
