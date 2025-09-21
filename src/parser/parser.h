// TODO: add 42 header
// TODO: remove rp prefix from parsing function
// TODO: add prefix to struct name so it doesn't conflict with game structs
#ifndef PARSER_H
#define PARSER_H

# include "../../libft/libft.h"
# include <fcntl.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <math.h>
# include "../arena/arena.h"
# include "../../minilibx-linux/mlx.h"

# define ARENA_ALLOC_SIZE (64 * 1)

typedef struct s_pplayer
{
	int x;
	int y;

}	t_pplayer;

typedef struct s_ptexture
{
	char *path;
	int width;
	int height;
}	t_ptexture;

typedef struct s_pcolor
{
	int r;
	int g;
	int b;
	int rgb;
}	t_pcolor;

typedef struct s_parser_data
{
	t_arena *arena;
	t_ptexture no_tex;
	t_ptexture so_tex;
	t_ptexture we_tex;
	t_ptexture ea_tex;
	t_pcolor *flor;
	t_pcolor *ceiling;
	char **map;
	int map_height;
	int map_width;
	t_pplayer *player;

}	t_parser_data;

void rp_check_args(char *argv[], int argc);
void rp_init_data(t_parser_data *data);
void rp_get_config(char *file, t_parser_data *data);
void rp_check_config(char *line, t_parser_data *data, int *started_map, int *count);
void rp_check_map(char *line, t_parser_data *data, int *count);
void rp_line(char *line, t_parser_data *data, int *started_map, int *count);
void check_required_elements(t_parser_data *data);
void rp_check_wall_1(t_parser_data *data);
void rp_check_wall_2(t_parser_data *data);
void rp_check_spaces(t_parser_data *data);
void rp_vertical_spaces(t_parser_data *data, int i, int j, int len);
void rp_horizontal_spaces(t_parser_data *data, int i, int j);
void rp_check_characters(t_parser_data *data);
void set_position(t_parser_data *data, int *pos_player);
void rp_valid_map(t_parser_data *data);
void parse_rgb_value(char **p, int *value);
void validate_rgb_separator(char **p);
void validate_rgb_end(char **p);
void ft_error(char *msg);
char *ws_sk(char *str);
void check_xpm(char *line);
int texter(char *line , t_parser_data *data);
int color(char *line , t_parser_data *data);
void cpy_map(char *line , t_parser_data *data , int *count);
int	parse(int ac, char **av, t_parser_data *p_data);

#endif /* PARSER_H */
