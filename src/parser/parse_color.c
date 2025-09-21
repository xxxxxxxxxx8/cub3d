// TODO: add 42 header
// TODO: fix norminette
#include "parser.h"

void set_color(t_parser_data *data, char type, int r, int g, int b)
{
	if (type == 'F')
	{
		if (data->flor->r != -1)
			ft_error("Duplicate floor color");
		data->flor->r = r;
		data->flor->g = g;
		data->flor->b = b;
		data->flor->rgb = (r << 16) | (g << 8) | b;
	}
	else if (type == 'C')
	{
		if (data->ceiling->r != -1)
			ft_error("Duplicate ceiling color");
		data->ceiling->r = r;
		data->ceiling->g = g;
		data->ceiling->b = b;
		data->ceiling->rgb = (r << 16) | (g << 8) | b;
	}
}

void validate_rgb_end(char **p)
{
	while (**p && **p == ' ')
		(*p)++;
	if (**p != '\0' && **p != '\n')
		ft_error("Invalid characters after RGB values");
}

void validate_rgb_separator(char **p)
{
	if (**p != ',')
		ft_error("RGB values must be separated by commas");
	(*p)++;
}

void parse_rgb_value(char **p, int *value)
{
	char *start;
	
	while (**p && **p == ' ') (*p)++;
	if (!ft_isdigit(**p))
		ft_error("RGB values must be digits");
	
	start = *p;
	*value = ft_atoi(start);
	
	if (*value < 0 || *value > 255)
		ft_error("RGB values must be between 0 and 255");
	
	while (**p && ft_isdigit(**p))
		(*p)++;
	
	while (**p && **p == ' ')
		(*p)++;
}

void check_virgule(char *str)
{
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
	check_virgule(p);
	
	parse_rgb_value(&p, r);
	validate_rgb_separator(&p);
	
	parse_rgb_value(&p, g);
	validate_rgb_separator(&p);
	
	parse_rgb_value(&p, b);
	
	validate_rgb_end(&p);
}

int color(char *line, t_parser_data *data)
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
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
		ft_error("RGB must be 0-255");
	set_color(data, type, r, g, b);
	return (1);
}
