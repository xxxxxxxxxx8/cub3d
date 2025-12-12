/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 15:48:04 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2025/12/08 15:48:15 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

void check_xpm(char *line)
{
    int len;
    int fd;
	char *path;

	path = ws_sk(line);
    len = ft_strlen(line);
	while (len > 0 && (path[len - 1] == '\n' || path[len - 1] == ' '
			|| path[len - 1] == '\t'))
    {
        line[len - 1] = '\0';
        len--;
    }
    if (len < 5 || ft_strncmp(line + len - 4, ".xpm", 4) != 0)
        ft_error("Texture must be .xpm");
    fd = open(line, O_RDONLY);
    if (fd < 0)
        ft_error("Cannot open texture file");
    close(fd);
}

int is_map_line(char *line)
{
	char *p;

	p = ws_sk(line);
	if (*p == '\0')
		return (0);
	while (*p && *p != '\n')
	{
		if (*p != '0' && *p != '1' && *p != 'N' && *p != 'S'
			&& *p != 'E' && *p != 'W' && *p != ' ')
			return (0);
		p++;
	}
	return (1);
}

t_list *arena_lstnew(t_arena *arena, void *content)
{
	t_list *node;
	node = arena_alloc(arena, sizeof(t_list));
	if (!node) return NULL;
	node->content = content;
	node->next = NULL;
	return node;
}

static void copy_map_line(char *line , t_parser_data *data,int *count)
{
	int len ;
	t_list *new_node;
	char *dup;

	len = ft_strlen(line);
	if(len > 0 && line[len - 1] == '\n')
	{
		line[len - 1] = '\0';
		len--;
	}
	if( len > data->map_width)
		data->map_width = len;
	dup = arena_strdup(&data->arena, line);
	if(!dup)
		ft_error("Memory allocation failed");
	new_node = arena_lstnew(&data->arena, dup);
	if(!new_node)
		ft_error("Memory allocation failed");
	ft_lstadd_back(&data->map_lines , new_node);
	(*count)++;
}

static void	process_line(char *line, t_parser_data *data,
		int *map_state, int *count)
{
	char	*p;

	p = ws_sk(line);
	if (*p == '\0')
	{
		if (*map_state == 1)
			*map_state = 2;
		return ;
	}
	if (*map_state == 2)
		ft_error("Invalid map: empty line inside or after map");
	if (*map_state == 0)
	{
		if (parse_texture(p, data) || parse_color(p, data))
			return ;
		else if (is_map_line(p))
		{
			*map_state = 1;
			copy_map_line(p, data, count);
		}
		else
			ft_error("Invalid character in config");
	}
	else if (*map_state == 1)
	{
		if (is_map_line(p))
			copy_map_line(p, data, count);
		else
			ft_error("Invalid map content");
	}
}


static void	convert_list_to_array(t_parser_data *data, int count)
{
	t_list	*tmp;
	t_list	*next;
	int		i;

	data->map = arena_alloc(&data->arena, sizeof(char *) * (count + 1));
	if (!data->map)
		ft_error("Memory allocation failed");
	tmp = data->map_lines;
	i = 0;
	while (tmp)
	{
		data->map[i] = (char *)tmp->content;
		next = tmp->next;
		tmp = next;
		i++;
	}
	data->map[i] = NULL;
	data->map_lines = NULL;
}
void get_config(char *file, t_parser_data *data)
{
	int fd;
	char *line;
	int map_state;
	int count;

	fd = open(file, O_RDONLY);
	if (fd < 0)
		ft_error("Cannot open file");
	map_state = 0;
	count = 0;
	while ((line = get_next_line(fd)))
	{
		process_line(line, data, &map_state, &count);
		free(line);
	}
	close(fd);
	data->map_height = count;
	if (count == 0)
		ft_error("No map found in file");
	convert_list_to_array(data, count);
}

void pad_map(t_parser_data *data)
{
	int		i;
	int		len;
	char	*row;

	i = 0;
	while (i < data->map_height)
	{
		len = ft_strlen(data->map[i]);
		if (len < data->map_width)
		{
			row = arena_alloc(&data->arena, (data->map_width + 1) * sizeof(char));
			if (!row)
				ft_error("Memory allocation failed");
			ft_memset(row, ' ', data->map_width);
			ft_memcpy(row, data->map[i], len);
			row[data->map_width] = '\0';
			data->map[i] = row;
		}
		i++;
	}
}
