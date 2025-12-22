/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 11:11:56 by ybouryal          #+#    #+#             */
/*   Updated: 2025/12/18 16:07:28 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAY_H
#define RAY_H

#include "common.h"

void ray_init(t_game *game, t_ray *ray, double ray_angle);

void ray_cast(t_game *game, t_ray *ray);

void cast_all_rays(t_game *game);

#endif /* RAY_H */
