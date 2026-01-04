/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 19:10:13 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 16:00:57 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <math.h>
#include "hit.h"
#include "game.h"

static void		find_horz_hit(t_game *game, t_ray *ray, t_hit *hit);
static void		find_vert_hit(t_game *game, t_ray *ray, t_hit *hit);

void	ray_cast(t_game *game, t_ray *ray)
{
	t_hit	h;
	t_hit	v;

	h.found = 0;
	v.found = 0;
	find_horz_hit(game, ray, &h);
	find_vert_hit(game, ray, &v);
	hit_distance(&game->player, &h, &v);
	if (h.dist > v.dist)
	{
		ray->distance = v.dist;
		ray->hit_x = v.x;
		ray->hit_y = v.y;
		ray->v_hit = 1;
	}
	else
	{
		ray->distance = h.dist;
		ray->hit_x = h.x;
		ray->hit_y = h.y;
		ray->v_hit = 0;
	}
}

static void	find_horz_hit(t_game *game, t_ray *ray, t_hit *hit)
{
	double	intercept[2];
	double	step[2];

	intercept[1] = floor(game->player.y / game->sett.tile_size)
		* game->sett.tile_size;
	if (ray->dir_down)
		intercept[1] += game->sett.tile_size;
	intercept[0] = game->player.x + (intercept[1] - game->player.y)
		* ray->inv_angle_tan;
	step[1] = game->sett.tile_size;
	if (ray->dir_up)
		step[1] *= -1;
	step[0] = game->sett.tile_size * ray->inv_angle_tan;
	if ((ray->dir_left && step[0] > 0) || (ray->dir_right && step[0] < 0))
		step[0] *= -1;
	while (intercept[1] >= 0
		&& intercept[1] < game->map.height * game->sett.tile_size
		&& intercept[0] >= 0
		&& intercept[0] < game->map.width * game->sett.tile_size)
	{
		if (check_hit(game, intercept[0], intercept[1] - ray->dir_up, hit))
			return ;
		intercept[0] += step[0];
		intercept[1] += step[1];
	}
}

static void	find_vert_hit(t_game *game, t_ray *ray, t_hit *hit)
{
	double	intercept[2];
	double	step[2];

	intercept[0] = floor(game->player.x / game->sett.tile_size)
		* game->sett.tile_size;
	if (ray->dir_right)
		intercept[0] += game->sett.tile_size;
	intercept[1] = game->player.y + (intercept[0] - game->player.x)
		* ray->angle_tan;
	step[0] = game->sett.tile_size;
	if (ray->dir_left)
		step[0] *= -1;
	step[1] = game->sett.tile_size * ray->angle_tan;
	if ((ray->dir_up && step[1] > 0) || (ray->dir_down && step[1] < 0))
		step[1] *= -1;
	while (intercept[1] >= 0
		&& intercept[1] < game->map.height * game->sett.tile_size
		&& intercept[0] >= 0
		&& intercept[0] < game->map.width * game->sett.tile_size)
	{
		if (check_hit(game, intercept[0] - ray->dir_left, intercept[1], hit))
			return ;
		intercept[0] += step[0];
		intercept[1] += step[1];
	}
}
