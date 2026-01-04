# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/21 12:45:24 by ybouryal          #+#    #+#              #
#    Updated: 2025/12/08 14:42:04 by 0xC1ph3rX        ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME        := cub3d

# Directories
SRC_DIR     := src
ARENA_DIR   := src/arena
GRAPHICS_DIR:= src/graphics
PARSER_DIR  := src/parser
BUILD_DIR   := build
LIBFT_DIR   := libft
MLX_DIR     := /usr/include/minilibx-linux/

# Source files
SRCS := \
$(ARENA_DIR)/arena_init.c \
$(ARENA_DIR)/arena_mem.c \
$(ARENA_DIR)/arena_state.c \
$(SRC_DIR)/game.c \
$(SRC_DIR)/map.c \
$(SRC_DIR)/player.c \
$(SRC_DIR)/render.c \
$(GRAPHICS_DIR)/graphics.c \
$(GRAPHICS_DIR)/image.c \
$(GRAPHICS_DIR)/texture.c \
$(GRAPHICS_DIR)/window.c \
$(GRAPHICS_DIR)/renderer.c \
$(PARSER_DIR)/parse_args.c \
$(PARSER_DIR)/parse_color.c \
$(PARSER_DIR)/parse_map.c \
$(PARSER_DIR)/parser.c \
$(PARSER_DIR)/parse_texture.c \
$(PARSER_DIR)/utils_map.c \
$(PARSER_DIR)/utils_validate.c \
$(PARSER_DIR)/utils_color.c \
$(PARSER_DIR)/validate_map.c \
$(SRC_DIR)/main.c \
$(SRC_DIR)/hooks.c \
$(SRC_DIR)/ray.c \
$(SRC_DIR)/hit.c \
$(SRC_DIR)/hit_utils.c \
$(SRC_DIR)/settings.c \
$(SRC_DIR)/draw.c \
$(SRC_DIR)/utils.c

# Headers
INCS := \
-I$(SRC_DIR) \
-I$(ARENA_DIR) \
-I$(GRAPHICS_DIR) \
-I$(PARSER_DIR) \
-I$(LIBFT_DIR) \
-I$(MLX_DIR)

# Libs
LIBFT      := $(LIBFT_DIR)/libft.a
MLX        := $(MLX_DIR)/libmlx.a

# Object files go to build/
OBJS := $(SRCS:.c=.o)
OBJ_FILES := $(addprefix $(BUILD_DIR)/, $(notdir $(OBJS)))

# Compiler/flags
CC      := cc
CFLAGS  := -g -Wall -Werror -Wextra $(INCS)
LDFLAGS := -L$(LIBFT_DIR) -lft -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

.PHONY: all clean fclean re libft mlx

all: $(NAME)

$(NAME): $(BUILD_DIR) $(LIBFT) $(OBJ_FILES)
	$(CC) $(OBJ_FILES) $(LDFLAGS) -o $(NAME)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: $(ARENA_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: $(GRAPHICS_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: $(PARSER_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	rm -rf $(BUILD_DIR)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re: fclean all
