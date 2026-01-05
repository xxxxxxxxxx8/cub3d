/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 19:09:10 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 15:57:55 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HIT_H
# define HIT_H

# include "common.h"
# include "player.h"
# include "ray.h"

typedef struct s_hit
{
	double	x;
	double	y;
	double	dist;
	int		found;
}	t_hit;

void	ray_cast(t_game *game, t_ray *ray);

double	calc_distance(t_player *p, double x, double y);

void	hit_distance(t_player *p, t_hit *h_hit, t_hit *v_hit);

int		check_hit(t_game *game, double *ic, int *o, t_hit *hit);

#endif /* HIT_H */
