/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 01:57:07 by ybouryal          #+#    #+#             */
/*   Updated: 2025/12/18 16:00:22 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAP_H
# define MAP_H

# include "parser/parser.h"
# include "graphics/graphics.h"
# include "common.h"
# include "graphics/image.h"
# include <assert.h>

int		map_init(t_parser_data *p_data, t_map *map);

int		map_wall_at(t_map *map, int x, int y);

#endif /* MAP_H */
