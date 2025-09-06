# Compiler and flags
CC = cc
CFLAGS = -Wall -Werror -Wextra -g
RM = rm -rf

# Project name
NAME = cub3d

# Source files
SRCDIR = src
SOURCES = $(SRCDIR)/main.c \
		  $(SRCDIR)/parsing/parser_args.c \
		  $(SRCDIR)/parsing/parser.texter.c \
		  $(SRCDIR)/parsing/parser_color.c \
		  $(SRCDIR)/parsing/parser_map.c \
		  $(SRCDIR)/parsing/map_validation.c

# Object files
OBJECTS = $(SOURCES:.c=.o)

# Library directories
LIBFT_DIR = libft
ARENA_DIR = arena
MLX_DIR = minilibx-linux

# Library files
LIBFT = $(LIBFT_DIR)/libft.a
LIBFTPRINTF = $(LIBFT_DIR)/libftprintf.a
MLX = $(MLX_DIR)/libmlx_Linux.a

# Include directories
INCLUDES = -I$(LIBFT_DIR) -I$(ARENA_DIR) -I$(MLX_DIR)

# Linker flags
LDFLAGS = -L$(LIBFT_DIR) -lft -lftprintf -L$(MLX_DIR) -lmlx_Linux -lXext -lX11 -lm

# Colors for output
GREEN = \033[0;32m
RED = \033[0;31m
NC = \033[0m

# Build rules
all: $(NAME)

$(NAME): $(LIBFT) $(LIBFTPRINTF) $(MLX) $(OBJECTS)
	@echo "$(GREEN)Linking $(NAME)...$(NC)"
	$(CC) $(OBJECTS) $(LDFLAGS) -o $(NAME)
	@echo "$(GREEN)$(NAME) compiled successfully!$(NC)"

# Compile object files
%.o: %.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Build libft
$(LIBFT):
	@echo "$(GREEN)Building libft...$(NC)"
	make -C $(LIBFT_DIR)

# Build libftprintf (assuming it's part of libft)
$(LIBFTPRINTF): $(LIBFT)

# Build MLX library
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

# Clean object files
clean:
	@echo "$(RED)Cleaning object files...$(NC)"
	$(RM) $(OBJECTS)
	make -C $(LIBFT_DIR) clean

# Full clean
fclean: clean
	@echo "$(RED)Full clean...$(NC)"
	$(RM) $(NAME)
	make -C $(LIBFT_DIR) fclean
	@cd $(MLX_DIR) && rm -f libmlx.a libmlx_Linux.a obj/*.o 2>/dev/null || true

# Rebuild
re: fclean all

# Test with a map file
test: $(NAME)
	@if [ -f maps/1.cub ]; then \
		./$(NAME) maps/1.cub; \
	else \
		echo "$(RED)No test map found. Create maps/1.cub$(NC)"; \
	fi

# Debug build
debug: CFLAGS += -DDEBUG
debug: re

# Help
help:
	@echo "Available targets:"
	@echo "  all     - Build the project (default)"
	@echo "  clean   - Remove object files"
	@echo "  fclean  - Remove all generated files"
	@echo "  re      - Rebuild the project"
	@echo "  test    - Run the program with test map"
	@echo "  debug   - Build with debug flags"
	@echo "  help    - Show this help"

.PHONY: all clean fclean re test debug help
