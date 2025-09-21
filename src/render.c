/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 11:12:12 by ybouryal          #+#    #+#             */
/*   Updated: 2025/09/21 17:12:25 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"
#include "raycaster.h"

static void	draw_wall_slice(t_game *game, int x, t_ray_hit *hit);

static void	draw_floor_ceiling(t_game *game, int x, t_ray_hit *hit);

static void	draw_player(t_image *frame, t_player player);

int	render_frame(void *data)
{
	t_game		*game;
	int			x;
	t_ray_hit	hit;

	game = (t_game *)data;
	x = 0;
	while (x < CUB3D_WINDOW_WIDTH)
	{
		cast_ray(game, x, &hit);
		draw_wall_slice(game, x, &hit);
		draw_floor_ceiling(game, x, &hit);
		x++;
	}
	// draw_player(game->frame, game->player);
	window_display_image(game->screen, game->frame);
	return (0);
}

static void	draw_wall_slice(t_game *game, int x, t_ray_hit *hit)
{
	return ;
}

static void	draw_floor_ceiling(t_game *game, int x, t_ray_hit *hit)
{
	return ;
}

static void	draw_player(t_image *frame, t_player player)
{
	int	i;
	int	j;

	i = player.x;
	while (i < player.x + 20)
	{
		j = player.y;
		while (j < player.y + 20)
		{
			image_draw_pixel(frame, i, j, 0x00FF00);
			j++;
		}
		i++;
	}
}
