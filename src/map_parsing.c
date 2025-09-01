#include "cub3d.h"

static int	expand_map_capacity(char ***temp_map, int *capacity,
							t_parse_data *data)
{
	char	**new_temp_map;
	int		new_capacity;
	int		j;

	new_capacity = (*capacity) * 2;
	new_temp_map = arena_alloc(data->arena, sizeof(char*) * new_capacity);
	if (!new_temp_map)
		return (0);
	j = 0;
	while (j < *capacity - 1)
	{
		new_temp_map[j] = (*temp_map)[j];
		j++;
	}
	*temp_map = new_temp_map;
	*capacity = new_capacity;
	return (1);
}

static int	process_map_line(char *line, char ***temp_map, int *count,
						int *max_width, int *capacity, t_parse_data *data)
{
	if (!is_map_line(line) && ft_strlen(line) > 1)
	{
		ft_error("Invalid character in map or content after map");
		return (0);
	}
	if (*count >= *capacity - 1)
	{
		if (!expand_map_capacity(temp_map, capacity, data))
			return (0);
	}
	(*temp_map)[*count] = arena_strdup(data->arena, line);
	if ((size_t)ft_strlen(line) > (size_t)*max_width)
		*max_width = ft_strlen(line);
	(*count)++;
	return (1);
}

int	parse_map(int fd, char *first_line, t_parse_data *data)
{
	char	**temp_map;
	char	*line;
	int		capacity;
	int		count;
	int		max_width;

	capacity = 100;
	count = 0;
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
			if (!process_map_line(line, &temp_map, &count,
					&max_width, &capacity, data))
				return (0);
		}
	}
	data->map = normalize_map(temp_map, count, max_width, data);
	data->map_height = count;
	data->map_width = max_width;
	return (data->map != NULL);
}
