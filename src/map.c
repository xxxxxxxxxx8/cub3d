/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 11:32:17 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 01:59:56 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "map.h"
#include "game.h"

int	map_init(t_game *game, t_parser_data *p_data)
{
	t_map	*map;

	if (!game)
		return (GAME_ERR_PARAM);
	map = &game->map;
	if (!p_data || !map)
		return (GAME_ERR_PARAM);
	map->grid = p_data->map;
	map->width = p_data->map_width;
	map->height = p_data->map_height;
	return (0);
}

int	map_wall_at(t_game *game, int x, int y)
{
	t_map	*map;
	int		x_idx;
	int		y_idx;

	if (!game)
		return (GAME_ERR_PARAM);
	map = &game->map;
	if (x < 0 || x >= map->width * game->sett.tile_size
		|| y < 0 || y >= map->height * game->sett.tile_size)
		return (1);
	x_idx = floor((double)x / game->sett.tile_size);
	y_idx = floor((double)y / game->sett.tile_size);
	if (x_idx < 0 || x_idx >= map->width || y_idx < 0 || y_idx >= map->height)
		return (0);
	return (map->grid[y_idx][x_idx] == '1');
}
