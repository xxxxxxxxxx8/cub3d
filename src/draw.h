/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 03:34:32 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 03:36:15 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DRAW_H
# define DRAW_H

# include "game.h"
# include "ray.h"

typedef struct s_wall_bounds
{
	int		top;
	int		bottom;
	double	wall_h;
}	t_wall_bounds;

typedef struct s_col_state
{
	double	wall_top;
	double	tex_step;
	double	tex_pos;
	int		y;
	int		tex_y;
	int		color;
}	t_col_state;
typedef struct s_column_draw
{
	int		x;
	int		tex_x;
	int		top;
	int		bottom;
	double	wall_h;
}	t_column_draw;

typedef struct s_strip_draw
{
	int		x;
	int		top;
	int		bottom;
	double	wall_h;
}	t_strip_draw;

t_wall_bounds	get_wall_bounds(t_game *game, double dist, double proj);

t_texture		*pick_wall_texture(t_game *game, t_ray *ray);

int				get_wall_tex_x(t_game *game, t_texture *tex, t_ray *ray);

void			draw_textured_column(t_game *game, t_ray *ray, t_texture *tex,
					t_column_draw col);

void			draw_wall_strip_textured(t_game *game, t_ray *ray,
					t_strip_draw strip);

#endif /* DRAW_H */
