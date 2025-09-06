#ifndef CUB3_H
#define CUB3_H

#include "../../libft/libft.h"
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include "../../arena/arena.h"

typedef struct s_player
{
	int x;
	int y;

}t_player;

typedef struct t_texture
{
	char *path;
	int width;
	int height;
}s_texture;

typedef struct t_mlx
{
	void *mlx;
	void *win;
	void *img;
}s_mlx;

typedef struct t_color
{
	int r;
	int g;
	int b;
	int rgb;
}s_color;


typedef struct t_parser_data
{
	t_arena *arena;
	s_texture no_tex;
	s_texture so_tex;
	s_texture we_tex;
	s_texture ea_tex;
	s_color *flor;
	s_color *ceiling;
	char **map;
	int map_height;
	int map_width;
	s_mlx *minl;
	t_player *player;

}s_parser_data;

//parsing
void rp_check_args(char *argv[], int argc);
void rp_init_data(s_parser_data *data);
void rp_get_config(char *file,s_parser_data *data);
void check_required_elements(s_parser_data *data);
void check_map_enclosure(s_parser_data *data);
void rp_valid_map(s_parser_data *data);
void ft_error(char *msg);
char *ws_sk(char *str);
void check_xpm(char *line);
int texter(char *line , s_parser_data *data);
int color(char *line , s_parser_data *data);
void cpy_map(char *line , s_parser_data *data , int *count);
#endif
