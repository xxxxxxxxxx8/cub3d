/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 16:58:13 by ybouryal          #+#    #+#             */
/*   Updated: 2025/09/21 17:07:44 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raycaster.h"

static void	calc_ray_dir(
	t_game *game,
	double *ray_dir_x,
	double *ray_dir_y
);

static void	dda(
	t_game *game,
	double ray_dir_x,
	double ray_dir_y,
	t_ray_hit *hit
);

static void	wall_info(
	t_game *game,
	double ray_dir_x,
	double ray_dir_y,
	t_ray_hit *hit
);

void	cast_ray(t_game *game, int x, t_ray_hit *hit)
{
	double	ray_dir_x;
	double	ray_dir_y;

	calc_ray_dir(game, &ray_dir_x, &ray_dir_y);
	dda(game, ray_dir_x, ray_dir_y, hit);
	wall_info(game, ray_dir_x, ray_dir_y, hit);
	return ;
}

static void	calc_ray_dir(
	t_game *game,
	double *ray_dir_x,
	double *ray_dir_y
)
{
	return ;
}

static void	dda(
	t_game *game,
	double ray_dir_x,
	double ray_dir_y,
	t_ray_hit *hit
)
{
	return ;
}

static void	wall_info(
	t_game *game,
	double ray_dir_x,
	double ray_dir_y,
	t_ray_hit *hit
)
{
	return ;
}
