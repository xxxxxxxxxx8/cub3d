/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 11:32:17 by ybouryal          #+#    #+#             */
/*   Updated: 2025/09/21 11:33:26 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "map.h"
#include "game.h"
#include "graphics/image.h"

int	map_init(t_parser_data *p_data, t_map *map)
{
	// if (!p_data || !map)
	// 	return (GAME_ERR_PARAM);
	assert(p_data != NULL);
	assert(map != NULL);
	map->grid = p_data->map;
	map->width = p_data->map_width;
	map->height = p_data->map_height;
	return (0);
}

/*
 * Desc:	check if there is a wall at coordinate (x, y)
 *
 * @map:	map struct object
 * @x:		x coordinate in pixels
 * @y:		y coordinate in pixels
 *
 * Return:	True if there is a wall
 * 			False if there isn't a wall
 * */
int	map_wall_at(t_map *map, int x, int y)
{
	int	x_idx;
	int	y_idx;

	if (x < 0 || x >= map->width * CUB3D_TILE_SIZE
		|| y < 0 || y >= map->height * CUB3D_TILE_SIZE)
		return (1);
	x_idx = floor((double)x / CUB3D_TILE_SIZE);
	y_idx = floor((double)y / CUB3D_TILE_SIZE);
	 if (x_idx < 0 || x_idx >= CUB3D_NUM_COLS || y_idx < 0 || y_idx >= CUB3D_NUM_ROWS)
	 	return (0);
	return (map->grid[y_idx][x_idx] == '1');
}
