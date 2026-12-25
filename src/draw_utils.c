/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 20:14:35 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 20:14:35 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "draw.h"

t_texture	*pick_wall_texture(t_game *game, t_ray *ray)
{
	if (ray->v_hit)
	{
		if (ray->dir_right)
			return (&game->texs[0]);
		return (&game->texs[1]);
	}
	if (ray->dir_down)
		return (&game->texs[2]);
	return (&game->texs[3]);
}

int	get_wall_tex_x(t_game *game, t_texture *tex, t_ray *ray)
{
	int	offset;
	int	tex_x;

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
	if (!ray->v_hit && ray->dir_down)
		tex_x = tex->width - 1 - tex_x;
	return (tex_x);
}
