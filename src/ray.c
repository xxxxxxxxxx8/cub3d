/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 11:13:38 by ybouryal          #+#    #+#             */
/*   Updated: 2025/12/17 11:38:41 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ray.h"
#include "graphics/image.h"
#include "map.h"
#include "utils.h"
#include <float.h>

static double	calc_distance(t_player *p, double x, double y);

void	ray_init(t_game *game, t_ray *ray, double ray_angle)
{
	(void)game;
	ft_memset(ray, 0, sizeof(t_ray));
	ray->ray_angle = normalize_angle(ray_angle);
	ray->dir_down = sin(ray_angle) > 0;
	ray->dir_up = !ray->dir_down;
	ray->dir_right = cos(ray_angle) > 0;
	ray->dir_left = !ray->dir_right;
}

void	ray_cast(t_game *game, t_ray *ray)
{
	double	yintercept;
	double	xintercept;
	double	ystep;
	double	xstep;
	double	ynext;
	double	xnext;
	int	h_hit = 0;
	int	v_hit = 0;
	double	h_hit_y = 0.0;
	double	h_hit_x = 0.0;
	double	v_hit_y = 0.0;
	double	v_hit_x = 0.0;
	int	check_y;
	int	check_x;

	// Coordinate of the first horizontal intersection point
	yintercept = floor(game->player.y / CUB3D_TILE_SIZE) * CUB3D_TILE_SIZE;
	if (ray->dir_down)
		yintercept += CUB3D_TILE_SIZE;
	xintercept = game->player.x + (yintercept - game->player.y) / tan(ray->ray_angle);

	ystep = CUB3D_TILE_SIZE;
	if (ray->dir_up)
		ystep *= -1;
	xstep = CUB3D_TILE_SIZE / tan(ray->ray_angle);
	if ((ray->dir_left && xstep > 0) || (ray->dir_right && xstep < 0))
		xstep *= -1;

	ynext = yintercept;
	xnext = xintercept;
	while (ynext >= 0 && ynext < game->map.height * CUB3D_TILE_SIZE
			&& xnext >= 0 && xnext < game->map.width * CUB3D_TILE_SIZE)
	{
		check_y = (int)(ynext + (ray->dir_up ? -1 : 0));
		if (map_wall_at(&game->map, (int)xnext, check_y))
		{
			h_hit = 1;
			h_hit_y = ynext;
			h_hit_x = xnext;
			break ;
		}
		ynext += ystep;
		xnext += xstep;
	}


	// Coordinate of the first vertical intersection point
	xintercept = floor(game->player.x / CUB3D_TILE_SIZE) * CUB3D_TILE_SIZE;
	if (ray->dir_right)
		xintercept += CUB3D_TILE_SIZE;
	yintercept = game->player.y + (xintercept - game->player.x) * tan(ray->ray_angle);

	xstep = CUB3D_TILE_SIZE;
	if (ray->dir_left)
		xstep *= -1;
	ystep = CUB3D_TILE_SIZE * tan(ray->ray_angle);
	if ((ray->dir_up && ystep > 0) || (ray->dir_down && ystep < 0))
		ystep *= -1;

	ynext = yintercept;
	xnext = xintercept;
	while (ynext >= 0 && ynext <  game->map.height * CUB3D_TILE_SIZE
			&& xnext >= 0 && xnext < game->map.width * CUB3D_TILE_SIZE)
	{
		check_x = (int)(xnext + (ray->dir_left ? -1 : 0));
		if (map_wall_at(&game->map, check_x, (int)ynext))
		{
			v_hit = 1;
			v_hit_y = ynext;
			v_hit_x = xnext;
			break ;
		}
		ynext += ystep;
		xnext += xstep;
	}
	double h_dist = h_hit ? calc_distance(&game->player, h_hit_x, h_hit_y): INFINITY;
	double v_dist = v_hit ? calc_distance(&game->player, v_hit_x, v_hit_y): INFINITY;
	if (h_dist > v_dist)
	{
		ray->distance = v_dist;
		ray->hit_x = v_hit_x;
		ray->hit_y = v_hit_y;
		ray->v_hit = 1;
	}
	else
	{
		ray->distance = h_dist;
		ray->hit_x = h_hit_x;
		ray->hit_y = h_hit_y;
		ray->v_hit = 0;
	}
}

void	cast_all_rays(t_game *game)
{
	int		i;
	double	ray_angle;

	i = 0;
	ray_angle = game->player.angle - (CUB3D_FOV_ANGLE / 2);
	while (i < CUB3D_NUM_RAYS)
	{
		ray_init(game, &game->rays[i], ray_angle);
		ray_cast(game, &game->rays[i]);
		ray_angle += CUB3D_FOV_ANGLE / CUB3D_NUM_RAYS;
		i++;
	}
}

static double	calc_distance(t_player *p, double x, double y)
{
	double	distance;

	distance = sqrt((p->x - x) * (p->x - x) + (p->y - y) * (p->y - y));
	return (distance);
}
