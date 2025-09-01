#include "cub3d.h"

int	check_horizontal_borders(t_parse_data *data)
{
	int	i;

	i = 0;
	while (i < data->map_width)
	{
		if (data->map[0][i] != '1' && data->map[0][i] != ' ')
		{
			ft_error("Map must be surrounded by walls");
			return (0);
		}
		if (data->map[data->map_height - 1][i] != '1' && 
			data->map[data->map_height - 1][i] != ' ')
		{
			ft_error("Map must be surrounded by walls");
			return (0);
		}
		i++;
	}
	return (1);
}

int	check_vertical_borders(t_parse_data *data)
{
	int	i;

	i = 0;
	while (i < data->map_height)
	{
		if (data->map[i][0] != '1' && data->map[i][0] != ' ')
		{
			ft_error("Map must be surrounded by walls");
			return (0);
		}
		if (data->map[i][data->map_width - 1] != '1' && 
			data->map[i][data->map_width - 1] != ' ')
		{
			ft_error("Map must be surrounded by walls");
			return (0);
		}
		i++;
	}
	return (1);
}

int	flood_fill_validation(t_parse_data *data)
{
	char	**temp_map;
	int		i;
	int		result;

	temp_map = arena_alloc(data->arena, sizeof(char*) * data->map_height);
	if (!temp_map)
		return (0);
	i = 0;
	while (i < data->map_height)
	{
		temp_map[i] = arena_strdup(data->arena, data->map[i]);
		if (!temp_map[i])
			return (0);
		i++;
	}
	result = flood_fill(temp_map, data->map_width, data->map_height, 
					   (int)data->player.x, (int)data->player.y);
	return (result);
}

int	flood_fill(char **map, int width, int height, int x, int y)
{
	if (x < 0 || x >= width || y < 0 || y >= height)
	{
		ft_error("Player can reach map boundary");
		return (0);
	}
	if (map[y][x] == '1' || map[y][x] == 'X')
		return (1);
	if (map[y][x] == ' ')
	{
		ft_error("Player can reach empty space");
		return (0);
	}
	map[y][x] = 'X';
	if (!flood_fill(map, width, height, x + 1, y) ||
		!flood_fill(map, width, height, x - 1, y) ||
		!flood_fill(map, width, height, x, y + 1) ||
		!flood_fill(map, width, height, x, y - 1))
		return (0);
	return (1);
}

void	free_map_array(char **map, int height)
{
	(void)map;
	(void)height;
}
