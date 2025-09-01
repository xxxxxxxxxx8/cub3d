#ifndef CUB3D_STRUCT_H
# define CUB3D_STRUCT_H

#include "../arena/arena.h"

typedef struct s_color
{
	int r;
	int g;
	int b;
	int value;
}t_color;

typedef struct s_player
{
	double x;
	double y;
	char dir;
	int found;
}t_player;

typedef struct s_texture
{
	char *path;
	int width;
	int height;
}t_texture;

typedef struct s_parse_data {
	t_arena *arena;      // Memory arena for garbage collection
	t_texture no_tex;    // North texture
	t_texture so_tex;    // South texture 
	t_texture we_tex;    // West texture
	t_texture ea_tex;    // East texture
	t_color floor;       // Floor color
	t_color ceiling;     // Ceiling color
	char **map;          // Map grid
	int map_width;       // Map width
	int map_height;      // Map height
	t_player player;     // Player info
	int config_complete; // All config elements parsed
}t_parse_data;

typedef struct s_mlx
{
	void *mlx_ptr;
	void *win_ptr;
	void *img_ptr;
	char *img_data;
	int bpp;
	int line_len;
	int endian;
}t_mlx;

#endif