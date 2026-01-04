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

void get_wall_bounds(t_game *game, double dist , double proj , int *top , int *bottom , double *wall_h)
{
	if(dist < 0.0001)
		dist = 0.0001;
	*wall_h = (game->sett.tile_size / dist) * proj;

	*top = (int)(game->sett.win_h / 2.0 - *wall_h / 2.0);
	*bottom = (int)(game->sett.win_h / 2.0 + *wall_h / 2.0);

	*top = clamp(*top, 0, game->sett.win_h);
	*bottom = clamp(*bottom, 0, game->sett.win_h);
	if (*bottom <= *top)
		*bottom = *top + 1;

}

t_texture *pick_wall_texture(t_game *game , t_ray *ray)
{
	if(ray->v_hit)
	{
		if(ray->dir_right)
			return(&game->texs[0]); //EA
		else
			return(&game->texs[1]);	//WE
	}
	else
	{
		if(ray->dir_down)
			return(&game->texs[2]); //SO
		else
			return(&game->texs[3]); //NO
	}
}

/*flip texter and find offset*/
int get_wall_tex_x(t_game *game, t_texture *tex, t_ray *ray)
{
	int offset;
	int tex_x;

	if (ray->v_hit)
		offset = (int)ray->hit_y;
	else
		offset = (int)ray->hit_x;

	offset = offset % game->sett.tile_size;
	if (offset < 0)
		offset += game->sett.tile_size;

	tex_x = offset * tex->width / game->sett.tile_size;

	if (ray->v_hit && ray->dir_left)
		tex_x = tex->width - 1 - tex_x;
	if (!ray->v_hit && ray->dir_up)
		tex_x = tex->width - 1 - tex_x;
	return tex_x;
}
static int	get_shaded_color(int color, t_ray *ray)
{
	double	factor;
	int		rgb[3];

	/* 1. Calculate Depth Factor (Fog) */
	factor = 1.0 - (ray->distance / 1000.0);
	if (factor < 0.1)
		factor = 0.1;
	/* 2. Apply Directional Shadow (Side differentiation) */
	if (ray->v_hit)
		factor *= 0.9;
	/* 3. Scale RGB channels */
	rgb[0] = ((color >> 16) & 0xFF) * factor;
	rgb[1] = ((color >> 8) & 0xFF) * factor;
	rgb[2] = (color & 0xFF) * factor;
	return ((rgb[0] << 16) | (rgb[1] << 8) | rgb[2]);
}
/*draw one texterd coulmn*/
void draw_textured_column(t_game *game, t_ray *ray, t_texture *tex, int x,
		int top, int bottom, int tex_x, double wall_h)
{
	double wall_top;
	double tex_step;
	double tex_pos;
	int y;

	wall_top = (game->sett.win_h / 2.0) - (wall_h / 2.0);
	tex_step = (double)tex->height / wall_h;
	tex_pos = (top - wall_top) * tex_step;
	y = top;
	while (y < bottom)
	{
		int tex_y = (int)tex_pos;
		if (tex_y < 0)
			tex_y = 0;
		if (tex_y >= tex->height)
			tex_y = tex->height - 1;
		int	color = texture_get_pixel(tex, tex_x, tex_y);
		color = get_shaded_color(color, ray);
		image_draw_pixel(game->frame, x, y, color);
		tex_pos += tex_step;
		y++;
	}
}

void draw_wall_strip_textured(t_game *game, t_ray *ray, int x_start,
		int top, int bottom, double wall_h)
{
	t_texture *tex;
	int tex_x;
	int x;
	int x_end;

	tex = pick_wall_texture(game, ray);
	tex_x = get_wall_tex_x(game, tex, ray);
	x = x_start;
	x_end = x_start + game->sett.strip_width;
	if (x_end > game->sett.win_w)
		x_end = game->sett.win_w;
	while (x < x_end)
	{
		draw_textured_column(game, ray, tex, x, top, bottom, tex_x, wall_h);
		x++;
	}
}
