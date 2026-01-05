/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 11:13:38 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/03 19:33:31 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ray.h"
#include "utils.h"
#include "hit.h"
#include "game.h"
#include <math.h>

void	ray_init(t_game *game, t_ray *ray, double ray_angle)
{
	(void)game;
	ft_memset(ray, 0, sizeof(t_ray));
	ray->ray_angle = normalize_angle(ray_angle);
	ray->angle_tan = tan(ray_angle);
	if (fabs(ray->angle_tan) < 0.0000001)
		ray->inv_angle_tan = EPSILON;
	else
		ray->inv_angle_tan = 1.0 / ray->angle_tan;
	ray->fish_fix = cos(ray->ray_angle - game->player.angle);
	ray->dir_down = sin(ray_angle) > 0;
	ray->dir_up = !ray->dir_down;
	ray->dir_right = cos(ray_angle) > 0;
	ray->dir_left = !ray->dir_right;
}

void	cast_all_rays(t_game *game)
{
	int		i;
	double	ray_angle;

	i = 0;
	ray_angle = game->player.angle - (game->sett.fov_angle / 2);
	while (i < game->sett.num_rays)
	{
		ray_init(game, &game->rays[i], ray_angle);
		ray_cast(game, &game->rays[i]);
		ray_angle += game->sett.fov_angle / game->sett.num_rays;
		i++;
	}
}
