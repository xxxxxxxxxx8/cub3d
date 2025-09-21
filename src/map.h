/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 01:57:07 by ybouryal          #+#    #+#             */
/*   Updated: 2025/09/21 10:29:44 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAP_H
# define MAP_H

#include "parser/parser.h"
typedef struct s_map
{
	char		**grid;
	int			width;
	int			height;
}	t_map;

int	map_init(t_parser_data *p_data, t_map *map);

#endif /* MAP_H */
