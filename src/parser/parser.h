/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 15:48:24 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2025/12/11 21:44:15 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#ifndef PARSER_H
# define PARSER_H

# include "../../libft/libft.h"
# include <fcntl.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <math.h>
# include "../arena/arena.h"

# define ARENA_ALLOC_SIZE 64

typedef struct s_pplayer
{
	int		x;
	int		y;
	char	dir;
}	t_pplayer;

typedef struct s_ptexture
{
	char	*path;
	int		width;
	int		height;
}	t_ptexture;

typedef struct s_pcolor
{
	int	r;
	int	g;
	int	b;
	int	rgb;
}	t_pcolor;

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
	t_arena		arena;
}	t_parser_data;

/* parser.c */
int		parse(int ac, char **av, t_parser_data *p_data);

/* parse_args.c */
void	check_args(char *argv[], int argc);
void	init_data(t_parser_data *data);
char	*ws_sk(char *str);
void	ft_error(char *msg);

/* parse_map.c */
void	get_config(char *file, t_parser_data *data);
void	check_xpm(char *line);
void	pad_map(t_parser_data *data);
t_list	*arena_lstnew(t_arena *arena, void *content);

/* parse_texture.c */
int		parse_texture(char *line, t_parser_data *data);

/* parse_color.c */
int		parse_color(char *line, t_parser_data *data);

/* validate_map.c */
void	validate_map(t_parser_data *data);

#endif /* PARSER_H */

