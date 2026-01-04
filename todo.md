# player update
- update player movement update
## status: done

# cast all rays
- code the cast all rays function and add it to game_update function
## status: done

# switch from 2D to 3D
- code a function that draws walls, floor and ceilling using colors
## status: done

# remove leaks from parsing
- remove leaks from parsing when the ft_exit function is called
## status: undone

# depth shading to add more realism
## What to do
- add this function to adjust the color of the pixel to draw based on the distance
```c
static int	get_shaded_color(int color, t_ray *ray)
{
	double	factor;
	int		rgb[3];

	/* 1. Calculate Depth Factor (Fog) */
	factor = 1.0 - (ray->distance / 1000.0);
	if (factor < 0.1)
		factor = 0.1;
	/* 2. Apply Directional Shadow (Side differentiation) */
	if (ray->v_hit)
		factor *= 0.9;
	/* 3. Scale RGB channels */
	rgb[0] = ((color >> 16) & 0xFF) * factor;
	rgb[1] = ((color >> 8) & 0xFF) * factor;
	rgb[2] = (color & 0xFF) * factor;
	return ((rgb[0] << 16) | (rgb[1] << 8) | rgb[2]);
}
```
## Status: done

# remove sliding in the walls
## status: done

# norminette
- fix norminette
## What's fixed
libft/ft_itoa.c: OK!
libft/ft_atoi.c: OK!
libft/ft_putendl_fd.c: OK!
libft/ft_substr.c: OK!
libft/ft_isalpha.c: OK!
libft/ft_striteri.c: OK!
libft/ft_lstiter_bonus.c: OK!
libft/libft.h: OK!
libft/ft_strlcpy.c: OK!
libft/ft_lstsize_bonus.c: OK!
libft/ft_memset.c: OK!
libft/ft_lstmap_bonus.c: OK!
libft/ft_strmapi.c: OK!
libft/ft_memmove.c: OK!
libft/ft_strlcat.c: OK!
libft/ft_isalnum.c: OK!
libft/ft_lstlast_bonus.c: OK!
libft/ft_lstadd_back_bonus.c: OK!
libft/ft_strlen.c: OK!
libft/ft_putchar_fd.c: OK!
libft/ft_tolower.c: OK!
libft/ft_split.c: OK!
libft/ft_calloc.c: OK!
libft/get_next_line_utils.c: OK!
libft/ft_putnbr_fd.c: OK!
libft/ft_strrchr.c: OK!
libft/get_next_line.c: OK!
libft/ft_lstadd_front_bonus.c: OK!
libft/ft_putstr_fd.c: OK!
libft/ft_strncmp.c: OK!
libft/ft_memcmp.c: OK!
libft/ft_strnstr.c: OK!
libft/ft_bzero.c: OK!
libft/ft_memchr.c: OK!
libft/ft_strtrim.c: OK!
libft/ft_isascii.c: OK!
libft/ft_lstclear_bonus.c: OK!
libft/ft_strchr.c: OK!
libft/ft_memcpy.c: OK!
libft/ft_isprint.c: OK!
libft/ft_strjoin.c: OK!
libft/ft_strdup.c: OK!
libft/ft_toupper.c: OK!
libft/ft_lstnew_bonus.c: OK!
libft/ft_lstdelone_bonus.c: OK!
libft/ft_isdigit.c: OK!
libft/ft_printf/ft_putnbr_unsigned.c: OK!
libft/ft_printf/ft_putchar.c: OK!
libft/ft_printf/ft_putnbr_hexa_upper.c: OK!
libft/ft_printf/ft_printf.c: OK!
libft/ft_printf/ft_putnbr.c: OK!
libft/ft_printf/ft_pointer.c: OK!
libft/ft_printf/ft_strlen_o.c: OK!
libft/ft_printf/ft_putstr.c: OK!
libft/ft_printf/ft_putnbr_hexa_lower.c: OK!
src/hit.h: OK!
src/hooks.c: OK!
src/render.h: OK!
src/ray.h: OK!
src/hooks.h: OK!
src/map.c: OK!
src/player.c: OK!
src/main.c: OK!
src/settings.h: OK!
src/utils.h: OK!
src/common.h: OK!
src/player.h: OK!
src/ray.c: OK!
src/game.h: OK!
src/settings.c: OK!
src/hit_utils.c: OK!
src/game.c: OK!
src/map.h: OK!
src/hit.c: OK!
src/utils.c: OK!
src/arena/arena.h: OK!
src/arena/arena_init.c: OK!
src/arena/arena_state.c: OK!
src/arena/arena_mem.c: OK!
src/parser/parse_args.c: OK!
src/parser/parser.c: OK!
src/parser/parse_texture.c: OK!
src/parser/parse_map.c: OK!
src/parser/utils_validate.c: OK!
src/parser/utils_color.c: OK!
src/parser/utils_map.c: OK!
src/parser/validate_map.c: OK!
src/parser/parse_color.c: OK!
src/parser/parser.h: OK!
src/graphics/texture.c: OK!
src/graphics/image.h: OK!
src/graphics/window.c: OK!
src/graphics/graphics.c: OK!
src/graphics/image.c: OK!
src/graphics/texture.h: OK!
src/graphics/graphics.h: OK!
src/graphics/renderer.c: OK!
src/graphics/window.h: OK!
src/graphics/graphics_types.h: OK!
## What to fix
src/draw.c: Error!
src/render.c: Error!
src/draw.h: Error!
## status: undone
