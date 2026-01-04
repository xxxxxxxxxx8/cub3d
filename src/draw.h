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

# include "common.h"
# include "ray.h"
# include "game.h"

void		get_wall_bounds(t_game *game,
				double dist,
				double proj,
				int *top,
				int *bottom,
				double *wall_h);

t_texture	*pick_wall_texture(
				t_game *game,
				t_ray *ray);

int			get_wall_tex_x(
				t_game *game,
				t_texture *tex,
				t_ray *ray);

void		draw_textured_column(
				t_game *game,
				t_ray *ray,
				t_texture *tex,
				int x,
				int top,
				int bottom,
				int tex_x,
				double wall_h);

void		draw_wall_strip_textured(t_game *game,
				t_ray *ray,
				int x_start,
				int top,
				int bottom,
				double wall_h);

#endif /* DRAW_H */
