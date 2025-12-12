/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 15:47:11 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2025/12/11 21:42:14 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int	parse(int ac, char **av, t_parser_data *p_data)
{
	check_args(av, ac);
	init_data(p_data);
	get_config(av[1], p_data);
	pad_map(p_data);
	validate_map(p_data);
	return (0);
}
