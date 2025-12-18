/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 11:30:34 by ybouryal          #+#    #+#             */
/*   Updated: 2025/09/21 11:32:10 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "player.h"

int	player_init(t_parser_data *p_data, t_player *player)
{
	assert(player != NULL);
	player->x = p_data->player.x * CUB3D_TILE_SIZE;
	player->y = p_data->player.y * CUB3D_TILE_SIZE;
	player->dir_x = 1;
	player->dir_y = 1;
	player->move_speed = 1;
	player->rot_speed = 1;
	player->plane_x = 10;
	player->plane_y = 10;
	return (0);
}
