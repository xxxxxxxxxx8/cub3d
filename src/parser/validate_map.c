/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 21:42:03 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2025/12/11 21:42:11 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static void	check_required_elements(t_parser_data *data)
{
	if (!data->no_tex.path)
		ft_error("Missing NO texture");
	if (!data->so_tex.path)
		ft_error("Missing SO texture");
	if (!data->we_tex.path)
		ft_error("Missing WE texture");
	if (!data->ea_tex.path)
		ft_error("Missing EA texture");
	if (data->flor.r == -1)
		ft_error("Missing floor color");
	if (data->ceiling.r == -1)
		ft_error("Missing ceiling color");
}

static void	check_walls(t_parser_data *data)
{
	int	i;
	int	j;

	j = 0;
	while (j < data->map_width)
	{
		if (data->map[0][j] != '1' && data->map[0][j] != ' ')
			ft_error("Map must be surrounded by walls");
		if (data->map[data->map_height - 1][j] != '1'
			&& data->map[data->map_height - 1][j] != ' ')
			ft_error("Map must be surrounded by walls");
		j++;
	}
	i = 0;
	while (i < data->map_height)
	{
		if (data->map[i][0] != ' ' && data->map[i][0] != '1')
			ft_error("Map must be surrounded by walls");
		if (data->map[i][data->map_width - 1] != ' '
			&& data->map[i][data->map_width - 1] != '1')
			ft_error("Map must be surrounded by walls");
		i++;
	}
}

static void	check_map_chars(t_parser_data *data)
{
	int		i;
	int		j;
	char	c;

	i = 0;
	while (i < data->map_height)
	{
		j = 0;
		while (data->map[i][j])
		{
			c = data->map[i][j];
			if (c != '0' && c != '1' && c != 'N' && c != 'S' && c != 'E'
				&& c != 'W' && c != ' ')
				ft_error("Invalid character in map");
			j++;
		}
		i++;
	}
}

static void	get_player_position(t_parser_data *data, int *pos_player)
{
	int	i;
	int	j;

	i = 0;
	while (i < data->map_height)
	{
		j = 0;
		while (data->map[i][j])
		{
			if (data->map[i][j] == 'N' || data->map[i][j] == 'S'
				|| data->map[i][j] == 'E' || data->map[i][j] == 'W')
			{
				(*pos_player)++;
				data->player.x = j;
				data->player.y = i;
				data->player.dir = data->map[i][j];
				data->map[i][j] = '0';
			}
			j++;
		}
		i++;
	}
}

static void	check_neighbors(t_parser_data *data, int i, int j)
{
	if (data->map[i][j] != '0' && data->map[i][j] != 'N'
		&& data->map[i][j] != 'S' && data->map[i][j] != 'E'
		&& data->map[i][j] != 'W')
		return ;
	if (j + 1 >= data->map_width || data->map[i][j + 1] == ' ')
		ft_error("Map not closed");
	if (j == 0 || data->map[i][j - 1] == ' ')
		ft_error("Map not closed");
	if (i == 0 || data->map[i - 1][j] == ' ')
		ft_error("Map not closed");
	if (i + 1 >= data->map_height || data->map[i + 1][j] == ' ')
		ft_error("Map not closed");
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
			check_neighbors(data, i, j);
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
		ft_error("No map found");
	check_map_chars(data);
	get_player_position(data, &pos_player);
	if (pos_player != 1)
		ft_error("Map must have exactly one player");
	check_map_closed(data);
	check_walls(data);
}

