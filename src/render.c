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

/*draw ceiling + floor*/

static void render_floor_ceiling(t_game *game)
{
	int mid;
	int x;
	int ceil_y[2];
	int floor_y[2];

	mid = CUB3D_WINDOW_HEIGHT /2;
	ceil_y[0] = 0;
	ceil_y[1] = mid;
	floor_y[0] = mid;
	floor_y[1] =  CUB3D_WINDOW_HEIGHT ;

	 x = 0;
	 while(x < CUB3D_WINDOW_WIDTH)
	{
		image_draw_vline(game->frame , x , ceil_y,game->ceiling_color);
		image_draw_vline(game->frame , x , floor_y,game->floor_color);
		x++;
	} 
}

void	game_update(t_game *game, long delta_time)
{
	player_update(game, (double)delta_time);
	cast_all_rays(game);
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
	render_floor_ceiling(game);
	//map_render(game, &game->map);
	//player_render(game, &game->player);
	//rays_render(game);
	window_display_image(game->screen, game->frame);
}

void	map_render(t_game *game, t_map *map)
{
	int	col;
	int	row;
	int	x;
	int	y;

	col = 0;
	while (col < map->width)
	{
		row = 0;
		while (row < map->height)
		{
			x = col * CUB3D_TILE_SIZE;
			y = row * CUB3D_TILE_SIZE;

			if (map_wall_at(map, x, y))
				image_draw_tile(game->frame, x, y, 0xFF000000); // black for wall
			else
				image_draw_tile(game->frame, x, y, 0xFFFFFFFF); // white for empty space
			row++;
		}
		col++;
	}
}

#define PLAYER_SIZE 5

void	player_render(t_game *game, t_player *player)
{
	int	i;
	int	j;
	int	start_x = player->x - PLAYER_SIZE;
	int	end_x   = player->x + PLAYER_SIZE;
	int	start_y = player->y - PLAYER_SIZE;
	int	end_y   = player->y + PLAYER_SIZE;

	for (i = start_x; i <= end_x; i++)
	{
		for (j = start_y; j <= end_y; j++)
		{
			if (i >= 0 && i < game->map.width * CUB3D_TILE_SIZE &&
			    j >= 0 && j < game->map.height * CUB3D_TILE_SIZE)
			{
				image_draw_pixel(game->frame, i, j, 0xFFFFA500); // pink player
			}
		}
	}
}

void	rays_render(t_game *game)
{
	int		i;
	double	dx;
	double	dy;
	double	x;
	double	y;
	double	steps;

	i = 0;
	while (i < CUB3D_NUM_RAYS)
	{
		dx = game->rays[i].hit_x - game->player.x;
		dy = game->rays[i].hit_y - game->player.y;

		steps = fmax(fabs(dx), fabs(dy));
		dx /= steps;
		dy /= steps;

		x = game->player.x;
		y = game->player.y;

		while (steps-- > 0)
		{
			image_draw_pixel(game->frame, (int)x, (int)y, 0xFF0000FF);
			x += dx;
			y += dy;
		}
		i++;
	}
}
