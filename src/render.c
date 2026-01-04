/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 11:12:12 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 03:37:42 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"
#include "player.h"
#include "ray.h"
#include "utils.h"
#include "settings.h"
#include "draw.h"

static void render_floor_ceiling(t_game *game)
{
	int mid;
	int x;
	int ceil_y[2];
	int floor_y[2];

	mid = game->sett.win_h / 2;
	ceil_y[0] = 0;
	ceil_y[1] = mid;
	floor_y[0] = mid;
	floor_y[1] = game->sett.win_h;

	 x = 0;
	 while(x < game->sett.win_w)
	{
		image_draw_vline(game->frame , x , ceil_y,game->ceiling_color);
		image_draw_vline(game->frame , x , floor_y,game->floor_color);
		x++;
	} 
}

static void render_walls(t_game *game)
{
	int i ;
	double proj;

	proj = (game->sett.win_w / 2.0) / tan(game->sett.fov_angle / 2.0);
	i = 0;
	while(i < game->sett.num_rays)
	{
		t_ray *ray = &game->rays[i];
		double dist = ray->distance * ray->fish_fix;
		int top;
		int bottom;
		double wall_h;
		int x;
		get_wall_bounds(game, dist,proj,&top,&bottom,&wall_h);
		x = i * game->sett.strip_width;
		draw_wall_strip_textured(game,ray,x,top,bottom,wall_h);
		i++;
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
	if (delta_time < game->sett.frame_time)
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
	render_walls(game);
	window_display_image(game->screen, game->frame);
}
