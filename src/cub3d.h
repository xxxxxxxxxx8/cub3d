#ifndef CUB3D_H
# define CUB3D_H

#include <fcntl.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "cub3_strcut.h"
#include "../libft/libft.h"
#include "../arena/arena.h"

# define VALID_MAP_CHARS "01NSEW "
# define TEXTURE_EXTENSIONS ".xpm"

int		parse_cub_file(char *filename, t_parse_data *data);
void	init_parse_data(t_parse_data *data);
void	cleanup_parse_data(t_parse_data *data);

int		parse_config_line(char *line, t_parse_data *data);
int		parse_texture(char **tokens, t_parse_data *data, char *identifier);
int		parse_color(char **tokens, t_parse_data *data, char *identifier);
int		parse_rgb_values(char *color_str, t_color *color);

int		is_map_line(char *line);
int		parse_map(int fd, char *first_line, t_parse_data *data);
int		validate_map(t_parse_data *data);
int		check_map_borders(t_parse_data *data);
int		check_horizontal_borders(t_parse_data *data);
int		check_vertical_borders(t_parse_data *data);
int		find_player(t_parse_data *data);
int		is_player_char(char c);
void	set_player_position(t_parse_data *data, int i, int j);
int		flood_fill_validation(t_parse_data *data);
int		flood_fill(char **map, int width, int height, int x, int y);
char	**normalize_map(char **raw_map, int height, int width, t_parse_data *data);
char	*normalize_map_line(char *raw_line, int width, t_parse_data *data);
int		handle_tab_in_line(char *line, int k, int width);
void	free_map_array(char **map, int height);

void	ft_error(char *str);
void	ft_check_args(int argc, char *argv[]);
char	**ft_split_whitespace(char *str);
int		ft_isspace(char c);
int		is_valid_map_char(char c);
void	free_split(char **split);
char	*ft_strstr(const char *haystack, const char *needle);
int		ft_strcmp(const char *s1, const char *s2);
void	*ft_realloc(void *ptr, size_t old_size, size_t new_size);

#endif