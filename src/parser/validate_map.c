/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 10:14:07 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2026/01/04 10:14:10 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static void	check_required_elements(t_parser_data *data)
{
	if (!data->no_tex.path)
		ft_error(data, "Missing NO texture");
	if (!data->so_tex.path)
		ft_error(data, "Missing SO texture");
	if (!data->we_tex.path)
		ft_error(data, "Missing WE texture");
	if (!data->ea_tex.path)
		ft_error(data, "Missing EA texture");
	if (data->flor.r == -1)
		ft_error(data, "Missing floor color");
	if (data->ceiling.r == -1)
		ft_error(data, "Missing ceiling color");
}

static void	check_walls(t_parser_data *data)
{
	int	i;
	int	j;

	j = 0;
	while (j < data->map_width)
	{
		if (data->map[0][j] != '1' && data->map[0][j] != ' ')
			ft_error(data, "Map must be surrounded by walls");
		if (data->map[data->map_height - 1][j] != '1'
			&& data->map[data->map_height - 1][j] != ' ')
			ft_error(data, "Map must be surrounded by walls");
		j++;
	}
	i = 0;
	while (i < data->map_height)
	{
		if (data->map[i][0] != ' ' && data->map[i][0] != '1')
			ft_error(data, "Map must be surrounded by walls");
		if (data->map[i][data->map_width - 1] != ' '
			&& data->map[i][data->map_width - 1] != '1')
			ft_error(data, "Map must be surrounded by walls");
		i++;
	}
}

static void	scan_map(t_parser_data *data, int *pos_player)
{
	int	y;

	y = 0;
	while (y < data->map_height)
	{
		scan_row(data, y, pos_player);
		y++;
	}
}

static void	check_map_closed(t_parser_data *data)
{
	int	i;
	int	j;

	i = 0;
	while (i < data->map_height)
	{
		j = 0;
		while (j < data->map_width)
		{
			if (data->map[i][j] == '0')
			{
				if (j + 1 >= data->map_width || data->map[i][j + 1] == ' ')
					ft_error(data, "Map not closed");
				if (j == 0 || data->map[i][j - 1] == ' ')
					ft_error(data, "Map not closed");
				if (i == 0 || data->map[i - 1][j] == ' ')
					ft_error(data, "Map not closed");
				if (i + 1 >= data->map_height || data->map[i + 1][j] == ' ')
					ft_error(data, "Map not closed");
			}
			j++;
		}
		i++;
	}
}

void	validate_map(t_parser_data *data)
{
	int	pos_player;

	pos_player = 0;
	check_required_elements(data);
	if (!data->map || !data->map_height)
		ft_error(data, "No map found");
	scan_map(data, &pos_player);
	if (pos_player != 1)
		ft_error(data, "Map must have exactly one player");
	check_map_closed(data);
	check_walls(data);
}
