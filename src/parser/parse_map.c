/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 08:23:04 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2026/01/04 08:23:04 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static int	handle_config_line(t_parser_data *data, char *line, int map_started,
		int *map_ended)
{
	if (is_line_empty(line))
	{
		if (map_started)
			*map_ended = 1;
		free(line);
		return (map_started);
	}
	if (*map_ended)
		ft_error(data, "Empty line inside map");
	if (parse_texture(line, data) || parse_color(line, data))
	{
		if (map_started)
			ft_error(data, "Configuration line after map");
		free(line);
		return (map_started);
	}
	add_map_line(data, line);
	return (1);
}

void	get_config(t_parser_data *data)
{
	char	*line;
	int		map_started;
	int		map_ended;

	map_started = 0;
	map_ended = 0;
	line = read_line(data);
	while (line)
	{
		map_started = handle_config_line(data, line, map_started, &map_ended);
		line = read_line(data);
	}
	if (!data->map_lines)
		ft_error(data, "No map found");
}

static char	**alloc_map_rows(t_parser_data *data, int height)
{
	char	**map;

	map = arena_alloc(&data->arena, sizeof(char *) * (height + 1));
	if ((intptr_t)map <= 0)
		ft_error(data, "Memory allocation failed");
	map[height] = NULL;
	return (map);
}

static void	fill_map_rows(t_parser_data *data, char **map, int width)
{
	t_list	*node;
	int		i;

	node = data->map_lines;
	i = 0;
	while (node)
	{
		map[i] = alloc_map_row(data, width);
		ft_memcpy(map[i], node->content, ft_strlen((char *)node->content));
		node = node->next;
		i++;
	}
}

void	pad_map(t_parser_data *data)
{
	char	**map;
	int		height;
	int		width;

	height = ft_lstsize(data->map_lines);
	if (height <= 0)
		ft_error(data, "No map found");
	width = get_map_width(data->map_lines);
	data->map_height = height;
	data->map_width = width;
	map = alloc_map_rows(data, height);
	fill_map_rows(data, map, width);
	data->map = map;
	ft_lstclear(&data->map_lines, free);
	data->map_lines = NULL;
}
