/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 15:56:04 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 15:58:06 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "hit.h"
#include "map.h"

double	calc_distance(t_player *p, double x, double y)
{
	double	distance;

	distance = sqrt((p->x - x) * (p->x - x) + (p->y - y) * (p->y - y));
	return (distance);
}

void	hit_distance(t_player *p, t_hit *h_hit, t_hit *v_hit)
{
	if (h_hit->found)
		h_hit->dist = calc_distance(p, h_hit->x, h_hit->y);
	else
		h_hit->dist = INFINITY;
	if (v_hit->found)
		v_hit->dist = calc_distance(p, v_hit->x, v_hit->y);
	else
		v_hit->dist = INFINITY;
}

int	check_hit(t_game *game, double *ic, int *o, t_hit *hit)
{
	if (map_wall_at(game, (int)ic[0] - o[0], (int)ic[1] - o[1]))
	{
		hit->found = 1;
		hit->x = ic[0];
		hit->y = ic[1];
		return (1);
	}
	return (0);
}
