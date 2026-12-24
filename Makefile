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

SRC_DIR     := src
ARENA_DIR   := src/arena
GRAPHICS_DIR:= src/graphics
PARSER_DIR  := src/parser
BUILD_DIR   := build
LIBFT_DIR   := libft
MLX_DIR     := minilibx-linux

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
$(SRC_DIR)/draw_utils.c \
$(SRC_DIR)/utils.c


INCS := \
-I$(SRC_DIR) \
-I$(GRAPHICS_DIR) \
-I$(PARSER_DIR) \
-I$(ARENA_DIR) \
-I$(LIBFT_DIR) \
-I.

LIBFT      := $(LIBFT_DIR)/libft.a
MLX        := $(MLX_DIR)/libmlx.a

OBJS := $(SRCS:.c=.o)
OBJ_FILES := $(addprefix $(BUILD_DIR)/, $(notdir $(OBJS)))

CC      := cc
CFLAGS  := -std=gnu17 -g -Wall -Werror -Wextra $(INCS)
LDFLAGS := -L$(LIBFT_DIR) -lft -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

.PHONY: all clean fclean re libft mlx

all: $(NAME)

$(OBJ_FILES): | $(MLX)

$(NAME): $(BUILD_DIR) $(LIBFT) $(OBJ_FILES)
	$(CC) $(OBJ_FILES) $(LDFLAGS) -o $(NAME)

$(MLX):
	[ -d $(MLX_DIR) ] || git clone --depth 1 https://github.com/42paris/minilibx-linux.git $(MLX_DIR)
	$(MAKE) -C $(MLX_DIR) || [ -f $(MLX) ]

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

$(BUILD_DIR)/%.o: $(GAME_DIR)/%.c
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
