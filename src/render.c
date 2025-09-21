/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 11:12:12 by ybouryal          #+#    #+#             */
/*   Updated: 2025/09/21 11:25:55 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "render.h"
#include "graphics/image.h"
#include "graphics/window.h"
#include "player.h"

void	draw_player(t_image *frame, t_player player)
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

int	render_frame(void *data)
{
	t_game	*game;
	game = (t_game *)data;
	draw_player(game->frame, game->player);
	window_display_image(game->screen, game->frame);
	return (0);
}
