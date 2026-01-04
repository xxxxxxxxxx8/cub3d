/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 08:23:01 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2026/01/04 08:23:01 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

static void	parser_cleanup(t_parser_data *data)
{
	if (!data)
		return ;
	if (data->current_line)
	{
		free(data->current_line);
		data->current_line = NULL;
	}
	if (data->map_lines)
		ft_lstclear(&data->map_lines, free);
	if (data->fd >= 0)
	{
		close(data->fd);
		data->fd = -1;
	}
	arena_destroy(&data->arena);
}

void	check_args(int ac, char **av, t_parser_data *data)
{
	int	fd;
	int	len;

	if (ac != 2)
		ft_error(data, "Usage: ./cub3D <map.cub>");
	len = ft_strlen(av[1]);
	if (len < 5 || ft_strncmp(av[1] + len - 4, ".cub", 4) != 0)
		ft_error(data, "Invalid map extension");
	fd = open(av[1], O_RDONLY);
	if (fd < 0)
		ft_error(data, "Cannot open map file");
	data->fd = fd;
}

void	ft_error(t_parser_data *data, const char *msg)
{
	parser_cleanup(data);
	if (msg && *msg)
	{
		write(2, "Error\n", 6);
		write(2, msg, ft_strlen(msg));
		write(2, "\n", 1);
	}
	else
		write(2, "Error\n", 6);
	exit(EXIT_FAILURE);
}

void	init_data(t_parser_data *data)
{
	if (!data)
		return ;
	ft_memset(data, 0, sizeof(t_parser_data));
	data->flor.r = -1;
	data->flor.g = -1;
	data->flor.b = -1;
	data->flor.rgb = -1;
	data->ceiling.r = -1;
	data->ceiling.g = -1;
	data->ceiling.b = -1;
	data->ceiling.rgb = -1;
	data->map = NULL;
	data->map_height = 0;
	data->map_width = 0;
	data->fd = -1;
	data->current_line = NULL;
	data->map_lines = NULL;
	if (arena_create(&data->arena, 1024 * 1024,
			ARENA_DEFAULT_ALIGNMENT) != ARENA_OK)
		ft_error(data, "Arena initialization failed");
}

char	*skip(char *str)
{
	while (*str && (*str == ' ' || *str == '\t'))
		str++;
	return (str);
}
