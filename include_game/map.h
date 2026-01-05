/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ybouryal <ybouryal@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 01:57:07 by ybouryal          #+#    #+#             */
/*   Updated: 2026/01/04 02:00:07 by ybouryal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAP_H
# define MAP_H

# include "common.h"

typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
}	t_map;

int	map_init(t_game *game, t_parser_data *p_data);

int	map_wall_at(t_game *game, int x, int y);

#endif /* MAP_H */
