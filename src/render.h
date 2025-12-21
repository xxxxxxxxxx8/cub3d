/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 11:11:02 by ybouryal          #+#    #+#             */
/*   Updated: 2025/12/18 16:18:44 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
#define RENDER_H

#include "game.h"
#include "graphics/image.h"
#include "graphics/window.h"
#include "player.h"
#include "ray.h"

void game_update(t_game *game, long delta_time);

void game_render(t_game *game);

int game_loop(void *data);

void map_render(t_game *game, t_map *map);

void ray_render(t_game *game, t_ray *ray);

void player_render(t_game *game, t_player *player);

void ray_cast(t_game *game, t_ray *ray);

#endif /* RENDER_H */
