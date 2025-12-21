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

t_ray	new_ray(t_game *game, double ray_angle)
{
	t_ray	ray;

	ft_memset(&ray, 0, sizeof(t_ray));
	ray.ray_angle = ray_angle;
	ray.dir_h = ray_angle > 0 && ray_angle < PI;
	ray.dir_v = ray_angle < 0.5 * PI || ray_angle > 1.5 * PI;
	return (ray);
}

void	ray_cast(t_game *game, t_ray *ray)
{
	int	yintercept;
	int	xintercept;
	double	ystep;
	double	xstep;
	int	ynext;
	int	xnext;
	int	h_hit;
	int	v_hit;
	int	h_hit_y;
	int	h_hit_x;
	int	v_hit_y;
	int	v_hit_x;

	// Coordinate of the first horizontal intersection point
	yintercept = floor(game->player.y / CUB3D_TILE_SIZE) * CUB3D_TILE_SIZE;
	if (!ray->dir_v)
		yintercept += CUB3D_TILE_SIZE;
	xintercept = game->player.x + (yintercept - game->player.y) / tan(ray->ray_angle);
	if (!ray->dir_h)
		xintercept += CUB3D_TILE_SIZE;

	ystep = CUB3D_TILE_SIZE;
	xstep = CUB3D_TILE_SIZE / tan(ray->ray_angle);

	ynext = yintercept;
	xnext = xintercept;
	while (ynext >= 0 && ynext < CUB3D_WINDOW_HEIGHT
			&& xnext >= 0 && xnext < CUB3D_WINDOW_WIDTH)
	{
		if (map_wall_at(&game->map, xnext, ynext))
		{
			h_hit = 1;
			h_hit_y = ynext;
			h_hit_x = xnext;
			break ;
		}
		else
		{
			ynext += ystep;
			xnext += xstep;
		}
	}
	ray->hit_x = h_hit_x;
	ray->hit_y = h_hit_y;
}

// void	cast_all_rays(t_game *game)
// {
//
// }
