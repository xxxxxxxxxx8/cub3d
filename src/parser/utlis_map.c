/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utlis_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 08:54:08 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2026/01/04 08:54:09 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

char	*alloc_map_row(t_parser_data *data, int width)
{
	char	*row;

	row = arena_alloc(&data->arena, width + 1);
	if ((intptr_t)row <= 0)
		ft_error(data, "Memory allocation failed");
	ft_memset(row, ' ', width);
	row[width] = '\0';
	return (row);
}

int	is_line_empty(const char *line)
{
	int	i;

	i = 0;
	while (line[i] && (line[i] == ' ' || line[i] == '\t' || line[i] == '\n'
			|| line[i] == '\r'))
		i++;
	return (line[i] == '\0');
}

void	trim_newline(char *line)
{
	size_t	len;

	len = ft_strlen(line);
	while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
	{
		line[len - 1] = '\0';
		len--;
	}
}

char	*read_line(t_parser_data *data)
{
	char	*line;

	line = get_next_line(data->fd);
	data->current_line = line;
	return (line);
}

void	add_map_line(t_parser_data *data, char *line)
{
	t_list	*node;

	trim_newline(line);
	node = ft_lstnew(line);
	if (!node)
	{
		data->current_line = NULL;
		free(line);
		ft_error(data, "Memory allocation failed");
	}
	ft_lstadd_back(&data->map_lines, node);
}

