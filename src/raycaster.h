/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 16:56:09 by ybouryal          #+#    #+#             */
/*   Updated: 2025/09/21 16:58:08 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYCASTER_H
# define RAYCASTER_H

# include "game.h"

typedef struct s_ray_hit
{
	int		map_x;
	int		map_y;
	int		side;
	double	perp_wall_dist;
	int		tex_num;
	double	tex_x;
}	t_ray_hit;

void	cast_ray(t_game *game, int x, t_ray_hit *hit);

#endif /* RAYCASTER_H */
