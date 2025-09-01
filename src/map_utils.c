#include "cub3d.h"

int	is_map_line(char *line)
{
	int	i;
	int	has_wall;

	i = 0;
	has_wall = 0;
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

int	is_valid_map_char(char c)
{
	return (c == '0' || c == '1' || c == 'N' || c == 'S' || 
			c == 'E' || c == 'W' || c == ' ' || c == '\n' || c == '\t');
}

char	**normalize_map(char **raw_map, int height, int width,
					t_parse_data *data)
{
	char	**normalized;
	int		i;

	normalized = arena_alloc(data->arena, sizeof(char*) * (height + 1));
	if (!normalized)
		return (NULL);
	i = 0;
	while (i < height)
	{
		normalized[i] = normalize_map_line(raw_map[i], width, data);
		if (!normalized[i])
			return (NULL);
		i++;
	}
	normalized[height] = NULL;
	return (normalized);
}

char	*normalize_map_line(char *raw_line, int width, t_parse_data *data)
{
	char	*normalized_line;
	int		j;
	int		k;

	normalized_line = arena_alloc(data->arena, width + 1);
	if (!normalized_line)
		return (NULL);
	j = 0;
	k = 0;
	while (raw_line[j] && k < width)
	{
		if (raw_line[j] == '\t')
			k = handle_tab_in_line(normalized_line, k, width);
		else if (raw_line[j] != '\n')
		{
			normalized_line[k] = raw_line[j];
			k++;
		}
		j++;
	}
	while (k < width)
	{
		normalized_line[k] = ' ';
		k++;
	}
	normalized_line[width] = '\0';
	return (normalized_line);
}

int	handle_tab_in_line(char *line, int k, int width)
{
	int	spaces;

	spaces = 4 - (k % 4);
	while (spaces > 0 && k < width)
	{
		line[k] = ' ';
		k++;
		spaces--;
	}
	return (k);
}
