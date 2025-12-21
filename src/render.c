/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 11:12:12 by ybouryal          #+#    #+#             */
/*   Updated: 2025/12/18 16:20:26 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"
#include "graphics/window.h"
#include "map.h"
#include "player.h"
#include "ray.h"
#include "utils.h"
#include <stdio.h>

void	game_update(t_game *game, long delta_time)
{
	// ray_cast(game, &game->rays[0]);
	player_update(game, (double)delta_time);
}

int	game_loop(void *data)
{
	static long	last_time = 0;
	long		now;
	long		delta_time;
	t_game		*game;

	game = (t_game *)data;
	if (game->keys.exit)
		return (window_stop(game->screen), 0);
	now = get_current_time_ms();
	delta_time = now - last_time;
	if (delta_time < CUB3D_FRAME_TIME)
		return (0);
	last_time = now;
	game_update(game, delta_time);
	game_render(game);
	return (0);
}

void	game_render(t_game *game)
{
	window_clear_image(game->screen);
	map_render(game, &game->map);
	player_render(game, &game->player);
	// ray_render(game, &game->rays[0]);
	window_display_image(game->screen, game->frame);
}

void	map_render(t_game *game, t_map *map)
{
	int	i;
	int	j;

	i = 0;
	while (i < CUB3D_NUM_COLS)
	{
		j = 0;
		while (j < CUB3D_NUM_ROWS)
		{
			if (map_wall_at(&game->map, i * CUB3D_TILE_SIZE, j * CUB3D_TILE_SIZE))
				image_draw_tile(game->frame, i * CUB3D_TILE_SIZE, j * CUB3D_TILE_SIZE, 0xFF000000);
			else
				image_draw_tile(game->frame, i * CUB3D_TILE_SIZE, j * CUB3D_TILE_SIZE, 0xFFFFFFFF);
			j++;
		}
		i++;
	}
}

void	player_render(t_game *game, t_player *player)
{
	int	i;
	int	j;

	printf("player.x %f; player.y %f\n", player->x, player->y);
	i = player->x - 10;
	while (i < player->x + 10)
	{
		j = player->y - 10;
		while (j < player->y + 10)
		{
			image_draw_pixel(game->frame, i, j, 0xFFFF00A0);
			j++;
		}
		i++;
	}
}

void	ray_render(t_game *game, t_ray *ray)
{
	int	x[2], y[2];

	x[0] = game->player.x;
	x[1] = ray->hit_x;
	y[0] = game->player.y;
	y[1] = ray->hit_y;
	image_draw_line(game->frame, x, y, 0xFFFF0000);
}
