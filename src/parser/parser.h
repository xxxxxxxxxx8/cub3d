/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 08:23:06 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2026/01/04 08:23:06 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "arena.h"
# include "libft.h"

typedef struct s_pplayer
{
	int			x;
	int			y;
	char		dir;
}				t_pplayer;

typedef struct s_rgb
{
	int			r;
	int			g;
	int			b;
}				t_rgb;

typedef struct s_ptexture
{
	char		*path;
	int			width;
	int			height;
}				t_ptexture;

typedef struct s_pcolor
{
	int			r;
	int			g;
	int			b;
	int			rgb;
}				t_pcolor;

typedef struct s_parser_data
{
	t_ptexture	no_tex;
	t_ptexture	so_tex;
	t_ptexture	we_tex;
	t_ptexture	ea_tex;
	t_pcolor	flor;
	t_pcolor	ceiling;
	char		**map;
	int			map_height;
	int			map_width;
	t_pplayer	player;
	t_list		*map_lines;
	int			fd;
	char		*current_line;
	t_arena		arena;
}				t_parser_data;

int				parse(int ac, char **av, t_parser_data *data);
void			check_args(int ac, char **av, t_parser_data *data);
void			init_data(t_parser_data *data);
char			*skip(char *str);
void			ft_error(t_parser_data *data, const char *msg);
void			get_config(t_parser_data *data);
void			pad_map(t_parser_data *data);
int				parse_texture(char *line, t_parser_data *data);
int				parse_color(char *line, t_parser_data *data);
void			validate_map(t_parser_data *data);
void			add_map_line(t_parser_data *data, char *line);
char			*read_line(t_parser_data *data);
void			trim_newline(char *line);
int				is_line_empty(const char *line);
char			*alloc_map_row(t_parser_data *data, int width);
int				is_valid_map_char(char c);
int				is_player_char(char c);
void			set_player(t_parser_data *data, int x, int y, char dir);
void			scan_row(t_parser_data *data, int y, int *pos_player);
void			skip_ref(char **p);
t_pcolor		*get_color_target(t_parser_data *data, char type);
int				get_map_width(t_list *lines);
#endif
