/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 15:47:58 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2025/12/08 15:48:17 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

void set_color(t_parser_data *data, char type, int r, int g, int b)
{
	t_pcolor *color;

	if(type == 'F')
		color = &data->flor;
	else
		color = &data->ceiling;
	if (color->r != -1)
			ft_error("Duplicate floor color");
	color->r = r;
	color->g = g;
	color->b = b;
	color->rgb = (r << 16) | (g << 8) | b; }

void parse_rgb_value(char **p, int *value)
{
	char *start;
	int len;
	
	while (**p && **p == ' ') (*p)++;
	if (!ft_isdigit(**p))
		ft_error("RGB values must be digits");
	
	start = *p;
	len = 0;
	while (ft_isdigit(start[len]))
		len++;
	if (len > 3)
		ft_error("RGB values must be between 0 and 255");
	*value = ft_atoi(start);
	
	if (*value < 0 || *value > 255)
		ft_error("RGB values must be between 0 and 255");
	
	while (**p && ft_isdigit(**p))
		(*p)++;
	while (**p && **p == ' ')
		(*p)++;
}

void check_commas(char *str) {
	int comma;

	comma = 0;
	while (*str && (*str == ' ' || *str == '\n'))
		str++;
	while (*str && *str != '\n')
	{
		if (*str == ',')
			comma++;
		str++;
	}
	if (comma != 2)
		ft_error("RGB must have two commas");
}

void get_rgb(char *p, int *r, int *g, int *b)
{
	check_commas(p);
	parse_rgb_value(&p, r);
	if (*p != ',')
		ft_error("RGB values must be separated by commas");
	p++;
	parse_rgb_value(&p, g);
	if (*p != ',')
		ft_error("RGB values must be separated by commas");
	p++;
	parse_rgb_value(&p, b);
	while (*p && *p == ' ')
		p++;
	if (*p != '\0' && *p != '\n')
		ft_error("Invalid characters after RGB values");
}

int parse_color(char *line, t_parser_data *data)
{
	char *str;
	int r;
	int g;
	int b;
	char type;

	str = ws_sk(line);
	if (*str != 'F' && *str != 'C')
		return (0);
	type = *str;
	str += 1;
	str = ws_sk(str);
	get_rgb(str, &r, &g, &b);
	set_color(data, type, r, g, b);
	return (1);
}
