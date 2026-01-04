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
int	apply_depth_shading(int color, double distance, double max_dist)
{
	double	factor;
	int		rgb[3];

	factor = 1.0 - (distance / max_dist);
	if (factor < 0.1)
		factor = 0.1;
	if (factor > 1.0)
		factor = 1.0;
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
hit.h: OK!
hooks.c: OK!
ray.h: OK!
hooks.h: OK!
map.c: OK!
player.c: OK!
main.c: OK!
settings.h: OK!
player.h: OK!
ray.c: OK!
game.h: OK!
settings.c: OK!
game.c: OK!
map.h: OK!
parser/parser.c: OK!
graphics/image.h: OK!
graphics/graphics.c: OK!
graphics/texture.h: OK!
graphics/graphics.h: OK!
graphics/graphics_types.h: OK!
## What to fix
render.h: Error!
draw.c: Error!
utils.h: Error!
common.h: Error!
render.c: Error!
draw.h: Error!
hit.c: Error!
utils.c: Error!
arena/arena.h: Error!
arena/arena_init.c: Error!
arena/arena_state.c: Error!
arena/arena_mem.c: Error!
parser/parse_args.c: Error!
parser/parse_texture.c: Error!
parser/parse_map.c: Error!
parser/validate_map.c: Error!
parser/parse_color.c: Error!
parser/parser.h: Error!
graphics/texture.c: Error!
graphics/window.c: Error!
graphics/image.c: Error!
graphics/window.h: Error!
## status: undone
