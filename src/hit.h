/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 19:09:10 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/03 19:33:21 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HIT_H
# define HIT_H

# include "common.h"
# include "ray.h"

typedef struct s_hit
{
	double	x;
	double	y;
	double	dist;
	int		found;
}	t_hit;

void	ray_cast(t_game *game, t_ray *ray);

#endif /* HIT_H */
