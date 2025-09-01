#include "cub3d.h"

int	validate_map(t_parse_data *data)
{
	if (!data->map || data->map_height == 0 || data->map_width == 0)
	{
		ft_error("Empty map");
		return (0);
	}
	if (!find_player(data))
		return (0);
	if (!check_map_borders(data))
		return (0);
	if (!flood_fill_validation(data))
		return (0);
	return (1);
}

int	find_player(t_parse_data *data)
{
	int	i;
	int	j;
	int	player_count;

	i = 0;
	player_count = 0;
	while (i < data->map_height)
	{
		j = 0;
		while (j < data->map_width)
		{
			if (is_player_char(data->map[i][j]))
			{
				if (++player_count > 1)
				{
					ft_error("Multiple players found in map");
					return (0);
				}
				set_player_position(data, i, j);
			}
			j++;
		}
		i++;
	}
	if (player_count == 0)
	{
		ft_error("No player found in map");
		return (0);
	}
	return (1);
}

int	is_player_char(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

void	set_player_position(t_parse_data *data, int i, int j)
{
	data->player.x = j + 0.5;
	data->player.y = i + 0.5;
	data->player.dir = data->map[i][j];
	data->player.found = 1;
	data->map[i][j] = '0';
}

int	check_map_borders(t_parse_data *data)
{
	if (!check_horizontal_borders(data))
		return (0);
	if (!check_vertical_borders(data))
		return (0);
	return (1);
}
