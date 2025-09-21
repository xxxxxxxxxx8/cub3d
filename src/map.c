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
#include <assert.h>

int	map_init(t_parser_data *p_data, t_map *map)
{
	assert(p_data != NULL);
	assert(map != NULL);
	map->grid = p_data->map;
	map->width = p_data->map_width;
	map->height = p_data->map_height;
	return (0);
}
