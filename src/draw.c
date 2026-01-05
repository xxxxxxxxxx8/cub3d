/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 03:33:54 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 03:36:25 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "draw.h"
#include "graphics/graphics_types.h"
#include "graphics/texture.h"
#include "utils.h"

t_wall_bounds	get_wall_bounds(t_game *game, double dist, double proj)
{
	t_wall_bounds	bounds;

	if (dist < 0.0001)
		dist = 0.0001;
	bounds.wall_h = (game->sett.tile_size / dist) * proj;
	bounds.top = (int)(game->sett.win_h / 2.0 - bounds.wall_h / 2.0);
	bounds.bottom = (int)(game->sett.win_h / 2.0 + bounds.wall_h / 2.0);
	bounds.top = clamp(bounds.top, 0, game->sett.win_h);
	bounds.bottom = clamp(bounds.bottom, 0, game->sett.win_h);
	if (bounds.bottom <= bounds.top)
		bounds.bottom = bounds.top + 1;
	return (bounds);
}

static int	get_shaded_color(int color, t_ray *ray)
{
	double	factor;
	int		rgb[3];

	factor = 1.0 - (ray->distance / 1000.0);
	if (factor < 0.1)
		factor = 0.1;
	if (ray->v_hit)
		factor *= 0.9;
	rgb[0] = ((color >> 16) & 0xFF) * factor;
	rgb[1] = ((color >> 8) & 0xFF) * factor;
	rgb[2] = (color & 0xFF) * factor;
	return ((rgb[0] << 16) | (rgb[1] << 8) | rgb[2]);
}

void	draw_textured_column(t_game *game, t_ray *ray, t_texture *tex,
		t_column_draw col)
{
	t_col_state	st;

	st.wall_top = (game->sett.win_h / 2.0) - (col.wall_h / 2.0);
	st.tex_step = (double)tex->height / col.wall_h;
	st.tex_pos = (col.top - st.wall_top) * st.tex_step;
	st.y = col.top;
	while (st.y < col.bottom)
	{
		st.tex_y = clamp((int)st.tex_pos, 0, tex->height - 1);
		st.color = texture_get_pixel(tex, col.tex_x, st.tex_y);
		st.color = get_shaded_color(st.color, ray);
		image_draw_pixel(game->frame, col.x, st.y, st.color);
		st.tex_pos += st.tex_step;
		st.y++;
	}
}

void	draw_wall_strip_textured(t_game *game, t_ray *ray, t_strip_draw strip)
{
	t_texture		*tex;
	t_column_draw	col;
	int				x_end;

	tex = pick_wall_texture(game, ray);
	col.tex_x = get_wall_tex_x(game, tex, ray);
	col.x = strip.x;
	col.top = strip.top;
	col.bottom = strip.bottom;
	col.wall_h = strip.wall_h;
	x_end = strip.x + game->sett.strip_width;
	if (x_end > game->sett.win_w)
		x_end = game->sett.win_w;
	while (col.x < x_end)
	{
		draw_textured_column(game, ray, tex, col);
		col.x++;
	}
}
