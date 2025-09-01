#include "cub3d.h"

int parse_cub_file(char *filename, t_parse_data *data)
{
	int fd;
	char *line;
	int map_started = 0;
	char *first_map_line = NULL;

	fd = open(filename, O_RDONLY);
	if (fd == -1)
		return (0);

	while ((line = get_next_line(fd)) != NULL)
	{
		if (line && ft_strlen(line) > 0 && line[0] != '\n')
		{
			if (!map_started && is_map_line(line))
			{
				map_started = 1;
				first_map_line = arena_strdup(data->arena, line);
				break;
			}
			else if (!map_started)
			{
				if (!parse_config_line(line, data))
				{
					close(fd);
					return (0);
				}
			}
		}
	}
	
	if (!line)
	{
		close(fd);
		return (0);
	}

	if (!data->no_tex.path || !data->so_tex.path || !data->we_tex.path || 
		!data->ea_tex.path || data->floor.r == -1 || data->ceiling.r == -1)
	{
		close(fd);
		ft_error("Missing configuration elements");
		return (0);
	}

	if (first_map_line)
	{
		if (!parse_map(fd, first_map_line, data))
		{
			close(fd);
			return (0);
		}
	}
	else
	{
		close(fd);
		ft_error("No map found");
		return (0);
	}

	close(fd);
	return (validate_map(data));
}

int parse_config_line(char *line, t_parse_data *data)
{
	char **tokens;
	int result = 0;

	if (!line || line[0] == '\n' || line[0] == '\0')
		return (1);

	tokens = ft_split_whitespace(line);
	if (!tokens || !tokens[0])
	{
		free_split(tokens);
		return (1); 
	}

	if (ft_strcmp(tokens[0], "NO") == 0)
		result = parse_texture(tokens, data, "NO");
	else if (ft_strcmp(tokens[0], "SO") == 0)
		result = parse_texture(tokens, data, "SO");
	else if (ft_strcmp(tokens[0], "WE") == 0)
		result = parse_texture(tokens, data, "WE");
	else if (ft_strcmp(tokens[0], "EA") == 0)
		result = parse_texture(tokens, data, "EA");
	else if (ft_strcmp(tokens[0], "F") == 0)
		result = parse_color(tokens, data, "F");
	else if (ft_strcmp(tokens[0], "C") == 0)
		result = parse_color(tokens, data, "C");
	else
	{
		free_split(tokens);
		ft_error("Unknown identifier in configuration");
		return (0);
	}

	free_split(tokens);
	return (result);
}

int parse_texture(char **tokens, t_parse_data *data, char *identifier)
{
	t_texture *tex = NULL;

	if (!tokens[1] || tokens[2])
	{
		ft_error("Invalid texture format");
		return (0);
	}

	// Assign to correct texture and check for duplicates first
	if (ft_strcmp(identifier, "NO") == 0)
		tex = &data->no_tex;
	else if (ft_strcmp(identifier, "SO") == 0)
		tex = &data->so_tex;
	else if (ft_strcmp(identifier, "WE") == 0)
		tex = &data->we_tex;
	else if (ft_strcmp(identifier, "EA") == 0)
		tex = &data->ea_tex;

	if (tex->path)
	{
		ft_error("Duplicate texture identifier");
		return (0);
	}

	// Check file extension
	if (!ft_strstr(tokens[1], ".xpm"))
	{
		ft_error("Texture must be .xpm file");
		return (0);
	}

	// Check if file exists
	int fd = open(tokens[1], O_RDONLY);
	if (fd == -1)
	{
		ft_error("Texture file not found");
		return (0);
	}
	close(fd);

	tex->path = arena_strdup(data->arena, tokens[1]);
	return (1);
}

int parse_color(char **tokens, t_parse_data *data, char *identifier)
{
	t_color *color = NULL;

	if (!tokens[1] || tokens[2])
	{
		ft_error("Invalid color format");
		return (0);
	}

	if (ft_strcmp(identifier, "F") == 0)
		color = &data->floor;
	else if (ft_strcmp(identifier, "C") == 0)
		color = &data->ceiling;

	if (color->r != -1)
	{
		ft_error("Duplicate color identifier");
		return (0);
	}

	return (parse_rgb_values(tokens[1], color));
}

int parse_rgb_values(char *color_str, t_color *color)
{
	char **rgb_tokens;
	int r, g, b;

	rgb_tokens = ft_split(color_str, ',');
	if (!rgb_tokens || !rgb_tokens[0] || !rgb_tokens[1] || !rgb_tokens[2] || rgb_tokens[3])
	{
		free_split(rgb_tokens);
		ft_error("Invalid RGB format");
		return (0);
	}

	r = ft_atoi(rgb_tokens[0]);
	g = ft_atoi(rgb_tokens[1]);
	b = ft_atoi(rgb_tokens[2]);

	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
	{
		free_split(rgb_tokens);
		ft_error("RGB values must be between 0 and 255");
		return (0);
	}

	color->r = r;
	color->g = g;
	color->b = b;
	color->value = (r << 16) | (g << 8) | b;

	free_split(rgb_tokens);
	return (1);
}
