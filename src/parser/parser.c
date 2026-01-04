/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 08:23:06 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2026/01/04 08:23:06 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include <unistd.h>

int	parse(int ac, char **av, t_parser_data *data)
{
	if (!data)
		return (1);
	init_data(data);
	check_args(ac, av, data);
	get_config(data);
	pad_map(data);
	validate_map(data);
	if (data->fd >= 0)
		close(data->fd);
	data->fd = -1;
	return (0);
}
