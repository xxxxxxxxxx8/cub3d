/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_texture.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 08:23:05 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2026/01/04 08:23:05 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include <fcntl.h>
#include <stdint.h>
#include <unistd.h>

static void	trim_texture_path(char *path)
{
	int	len;

	len = ft_strlen(path);
	while (len > 0 && (path[len - 1] == '\n'
			|| path[len - 1] == ' '
			|| path[len - 1] == '\t'))
	{
		path[len - 1] = '\0';
		len--;
	}
}

static void	check_xpm(t_parser_data *data, char *line)
{
	char	*path;
	int		fd;
	int		len;

	path = skip(line);
	trim_texture_path(path);
	len = ft_strlen(path);
	if (len < 5 || ft_strncmp(path + len - 4, ".xpm", 4) != 0)
		ft_error(data, "Texture must be .xpm");
	fd = open(path, O_RDONLY);
	if (fd < 0)
		ft_error(data, "Cannot open texture file");
	close(fd);
}

static int	parse_texture_line(char *line, const char *id, t_ptexture *tex,
		t_parser_data *data)
{
	if (ft_strncmp(line, id, 2) == 0 && (line[2] == ' ' || line[2] == '\t'))
	{
		line += 2;
		line = skip(line);
		check_xpm(data, line);
		if (tex->path)
			ft_error(data, "Duplicate texture");
		tex->path = arena_strdup(&data->arena, line);
		if ((intptr_t)tex->path <= 0)
			ft_error(data, "Memory allocation failed");
		return (1);
	}
	return (0);
}

int	parse_texture(char *line, t_parser_data *data)
{
	char	*p;

	p = skip(line);
	if (parse_texture_line(p, "NO", &data->no_tex, data))
		return (1);
	if (parse_texture_line(p, "SO", &data->so_tex, data))
		return (1);
	if (parse_texture_line(p, "WE", &data->we_tex, data))
		return (1);
	if (parse_texture_line(p, "EA", &data->ea_tex, data))
		return (1);
	return (0);
}
