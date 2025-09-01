#include "cub3d.h"

int is_map_line(char *line)
{
	int i = 0;
	int has_wall = 0;

	if (!line)
		return (0);

	while (line[i])
	{
		if (line[i] == '1')
			has_wall = 1;
		else if (!is_valid_map_char(line[i]))
			return (0);
		i++;
	}
	return (has_wall);
}

int is_valid_map_char(char c)
{
	return (c == '0' || c == '1' || c == 'N' || c == 'S' || 
			c == 'E' || c == 'W' || c == ' ' || c == '\n' || c == '\t');
}

int parse_map(int fd, char *first_line, t_parse_data *data)
{
	char **temp_map;
	char *line;
	int capacity = 100;
	int count = 0;
	int max_width = 0;

	temp_map = arena_alloc(data->arena, sizeof(char*) * capacity);
	if (!temp_map)
		return (0);

	temp_map[count] = arena_strdup(data->arena, first_line);
	max_width = ft_strlen(first_line);
	count++;

	while ((line = get_next_line(fd)) != NULL)
	{
		if (line && ft_strlen(line) > 0)
		{
			if (!is_map_line(line) && ft_strlen(line) > 1)
			{
				ft_error("Invalid character in map or content after map");
				return (0);
			}

			if (count >= capacity - 1)
			{
				char **new_temp_map;
				int new_capacity = capacity * 2;
				int j = 0;
				
				new_temp_map = arena_alloc(data->arena, sizeof(char*) * new_capacity);
				if (!new_temp_map)
					return (0);
				
				while (j < count)
				{
					new_temp_map[j] = temp_map[j];
					j++;
				}
				temp_map = new_temp_map;
				capacity = new_capacity;
			}

			temp_map[count] = arena_strdup(data->arena, line);
			if ((size_t)ft_strlen(line) > (size_t)max_width)
				max_width = ft_strlen(line);
			count++;
		}
	}

	data->map = normalize_map(temp_map, count, max_width, data);
	data->map_height = count;
	data->map_width = max_width;

	return (data->map != NULL);
}

char **normalize_map(char **raw_map, int height, int width, t_parse_data *data)
{
	char **normalized;
	int i, j, k;

	normalized = arena_alloc(data->arena, sizeof(char*) * (height + 1));
	if (!normalized)
		return (NULL);

	i = 0;
	while (i < height)
	{
		normalized[i] = arena_alloc(data->arena, width + 1);
		if (!normalized[i])
			return (NULL);

		j = 0;
		k = 0;
		while (raw_map[i][j] && k < width)
		{
			if (raw_map[i][j] == '\t')
			{
				int spaces = 4 - (k % 4);
				while (spaces > 0 && k < width)
				{
					normalized[i][k] = ' ';
					k++;
					spaces--;
				}
			}
			else if (raw_map[i][j] != '\n')
			{
				normalized[i][k] = raw_map[i][j];
				k++;
			}
			j++;
		}

		while (k < width)
		{
			normalized[i][k] = ' ';
			k++;
		}
		normalized[i][width] = '\0';
		i++;
	}
	normalized[height] = NULL;
	return (normalized);
}

int validate_map(t_parse_data *data)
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

int find_player(t_parse_data *data)
{
	int i, j;
	int player_count = 0;

	i = 0;
	while (i < data->map_height)
	{
		j = 0;
		while (j < data->map_width)
		{
			if (data->map[i][j] == 'N' || data->map[i][j] == 'S' || 
				data->map[i][j] == 'E' || data->map[i][j] == 'W')
			{
				player_count++;
				if (player_count > 1)
				{
					ft_error("Multiple players found in map");
					return (0);
				}
				data->player.x = j + 0.5;
				data->player.y = i + 0.5;
				data->player.dir = data->map[i][j];
				data->player.found = 1;
				data->map[i][j] = '0';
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

int check_map_borders(t_parse_data *data)
{
	int i;

	i = 0;
	while (i < data->map_width)
	{
		if (data->map[0][i] != '1' && data->map[0][i] != ' ')
		{
			ft_error("Map must be surrounded by walls");
			return (0);
		}
		if (data->map[data->map_height - 1][i] != '1' && data->map[data->map_height - 1][i] != ' ')
		{
			ft_error("Map must be surrounded by walls");
			return (0);
		}
		i++;
	}

	i = 0;
	while (i < data->map_height)
	{
		if (data->map[i][0] != '1' && data->map[i][0] != ' ')
		{
			ft_error("Map must be surrounded by walls");
			return (0);
		}
		if (data->map[i][data->map_width - 1] != '1' && data->map[i][data->map_width - 1] != ' ')
		{
			ft_error("Map must be surrounded by walls");
			return (0);
		}
		i++;
	}

	return (1);
}

int flood_fill_validation(t_parse_data *data)
{
	char **temp_map;
	int i;
	int result;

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

int flood_fill(char **map, int width, int height, int x, int y)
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
