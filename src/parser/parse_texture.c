/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_texture.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 15:48:09 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2025/12/11 21:42:18 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
 
static int	parse_texture_line(char *line, char *id, t_ptexture *tex, t_arena *arena)
{
	if (ft_strncmp(line, id, 2) == 0 && (line[2] == ' ' || line[2] == '\t'))
	{
		line += 2;
		line = ws_sk(line);
		check_xpm(line);
		if (tex->path)
			ft_error("Duplicate texture");
		tex->path = arena_strdup(arena, line);
		return (1);
	}
	return (0);
}

int	parse_texture(char *line, t_parser_data *data)
{
	char	*p;

	p = ws_sk(line);
	if (parse_texture_line(p, "NO", &data->no_tex, &data->arena))
		return (1);
	if (parse_texture_line(p, "SO", &data->so_tex, &data->arena))
		return (1);
	if (parse_texture_line(p, "WE", &data->we_tex, &data->arena))
		return (1);
	if (parse_texture_line(p, "EA", &data->ea_tex, &data->arena))
		return (1);
	return (0);
}
