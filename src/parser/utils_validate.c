/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_validate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 08:50:55 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2026/01/04 08:50:55 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int	is_valid_map_char(char c)
{
	if (c == '0' || c == '1' || c == ' ' || c == 'N')
		return (1);
	if (c == 'S' || c == 'E' || c == 'W')
		return (1);
	return (0);
}

int	is_player_char(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

void	set_player(t_parser_data *data, int x, int y, char dir)
{
	data->player.x = x;
	data->player.y = y;
	data->player.dir = dir;
	data->map[y][x] = '0';
}

void	scan_row(t_parser_data *data, int y, int *pos_player)
{
	int		x;
	char	c;

	x = 0;
	while (data->map[y][x])
	{
		c = data->map[y][x];
		if (!is_valid_map_char(c))
			ft_error(data, "Invalid character in map");
		if (is_player_char(c))
		{
			(*pos_player)++;
			set_player(data, x, y, c);
		}
		x++;
	}
}
