
CC = cc
CFLAGS = -Wall -Werror -Wextra -g
RM = rm -rf


NAME = cub3d


SRCDIR = src
SOURCES = $(SRCDIR)/main.c \
		  $(SRCDIR)/parsing/parser_args.c \
		  $(SRCDIR)/parsing/parser.texter.c \
		  $(SRCDIR)/parsing/parser_color.c \
		  $(SRCDIR)/parsing/parser_map.c \
		  $(SRCDIR)/parsing/map_validation.c 
		


OBJECTS = $(SOURCES:.c=.o)

LIBFT_DIR = libft
ARENA_DIR = arena
MLX_DIR = minilibx-linux

LIBFT = $(LIBFT_DIR)/libft.a
LIBFTPRINTF = $(LIBFT_DIR)/libftprintf.a
MLX = $(MLX_DIR)/libmlx_Linux.a

INCLUDES = -I$(LIBFT_DIR) -I$(ARENA_DIR) -I$(MLX_DIR)

LDFLAGS = -L$(LIBFT_DIR) -lft -lftprintf -L$(MLX_DIR) -lmlx_Linux -lXext -lX11 -lm

GREEN = \033[0;32m
RED = \033[0;31m
NC = \033[0m

all: $(NAME)

$(NAME): $(LIBFT) $(LIBFTPRINTF) $(MLX) $(OBJECTS)
	@echo "$(GREEN)Linking $(NAME)...$(NC)"
	$(CC) $(OBJECTS) $(LDFLAGS) -o $(NAME)
	@echo "$(GREEN)$(NAME) compiled successfully!$(NC)"

%.o: %.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(LIBFT):
	@echo "$(GREEN)Building libft...$(NC)"
	make -C $(LIBFT_DIR)

$(LIBFTPRINTF): $(LIBFT)

$(MLX):
	@echo "$(GREEN)Building MLX library...$(NC)"
	@cd $(MLX_DIR) && ./configure > /dev/null 2>&1 || true
	@cd $(MLX_DIR) && make -f Makefile.gen libmlx.a > /dev/null 2>&1 || true
	@cd $(MLX_DIR) && cp libmlx.a libmlx_Linux.a 2>/dev/null || true
	@if [ ! -f $(MLX) ]; then \
		echo "$(RED)MLX library build failed, trying alternative...$(NC)"; \
		cd $(MLX_DIR) && make > /dev/null 2>&1 || true; \
		cd $(MLX_DIR) && cp libmlx.a libmlx_Linux.a 2>/dev/null || true; \
	fi

clean:
	@echo "$(RED)Cleaning object files...$(NC)"
	$(RM) $(OBJECTS)
	make -C $(LIBFT_DIR) clean

fclean: clean
	@echo "$(RED)Full clean...$(NC)"
	$(RM) $(NAME)
	make -C $(LIBFT_DIR) fclean
	@cd $(MLX_DIR) && rm -f libmlx.a libmlx_Linux.a obj/*.o 2>/dev/null || true

re: fclean all

.PHONY: all clean fclean re
