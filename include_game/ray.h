/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 11:11:56 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/03 19:09:39 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAY_H
# define RAY_H

# include "common.h"

typedef struct s_ray
{
	double	ray_angle;
	double	angle_tan;
	double	inv_angle_tan;
	double	fish_fix;
	double	hit_x;
	double	hit_y;
	double	distance;
	int		dir_up;
	int		dir_down;
	int		dir_right;
	int		dir_left;
	int		v_hit;
}	t_ray;

void	ray_init(t_game *game, t_ray *ray, double ray_angle);

void	cast_all_rays(t_game *game);

#endif /* RAY_H */
