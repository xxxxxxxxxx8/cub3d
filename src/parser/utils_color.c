/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_color.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 08:52:18 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2026/01/04 08:52:18 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

void	skip_ref(char **p)
{
	while (**p && (**p == ' ' || **p == '\t'))
		(*p)++;
}

t_pcolor	*get_color_target(t_parser_data *data, char type)
{
	if (type == 'F')
		return (&data->flor);
	return (&data->ceiling);
}

int	get_map_width(t_list *lines)
{
	int	width;
	int	len;

	width = 0;
	while (lines)
	{
		len = ft_strlen((char *)lines->content);
		if (len > width)
			width = len;
		lines = lines->next;
	}
	return (width);
}
