/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 0xC1ph3rX <marvin@42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 08:23:03 by 0xC1ph3rX         #+#    #+#             */
/*   Updated: 2026/01/04 08:23:03 by 0xC1ph3rX        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static void	set_color(t_parser_data *data, char type, t_rgb rgb)
{
	t_pcolor	*color;

	color = get_color_target(data, type);
	if (color->r != -1)
	{
		if (type == 'F')
			ft_error(data, "Duplicate floor color");
		else
			ft_error(data, "Duplicate ceiling color");
	}
	color->r = rgb.r;
	color->g = rgb.g;
	color->b = rgb.b;
	color->rgb = (rgb.r << 16) | (rgb.g << 8) | rgb.b;
}

static void	parse_rgb_value(t_parser_data *data, char **p, int *value)
{
	int	val;

	skip_ref(p);
	if (!ft_isdigit(**p))
		ft_error(data, "RGB values must be digits");
	val = 0;
	while (**p && ft_isdigit(**p))
	{
		val = (val * 10) + (**p - '0');
		if (val > 255)
			ft_error(data, "RGB values must be between 0 and 255");
		(*p)++;
	}
	*value = val;
	skip_ref(p);
}

static void	parse_rgb_values(t_parser_data *data, char *line, t_rgb *rgb)
{
	char	*p;

	p = line;
	parse_rgb_value(data, &p, &rgb->r);
	if (*p != ',')
		ft_error(data, "RGB must use commas");
	p++;
	parse_rgb_value(data, &p, &rgb->g);
	if (*p != ',')
		ft_error(data, "RGB must use commas");
	p++;
	parse_rgb_value(data, &p, &rgb->b);
	while (*p && (*p == ' ' || *p == '\t'))
		p++;
	if (*p != '\0' && *p != '\n')
		ft_error(data, "Invalid characters after RGB values");
}

static int	parse_color_prefix(t_parser_data *data, char **p, char *type)
{
	skip_ref(p);
	if (**p != 'F' && **p != 'C')
		return (0);
	*type = **p;
	(*p)++;
	if (**p != ' ' && **p != '\t')
		ft_error(data, "Color must have at least one space after identifier");
	skip_ref(p);
	if (!ft_isdigit(**p))
		ft_error(data, "Color values must start with a digit");
	return (1);
}

int	parse_color(char *line, t_parser_data *data)
{
	char	*p;
	char	type;
	t_rgb	rgb;

	p = line;
	if (!parse_color_prefix(data, &p, &type))
		return (0);
	parse_rgb_values(data, p, &rgb);
	set_color(data, type, rgb);
	return (1);
}
