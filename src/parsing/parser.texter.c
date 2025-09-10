#include "../headers/cub3.h"
int is_so(char *str , s_parser_data *data)
{
	if(ft_strncmp(str,"SO ",3) == 0)
	{
		str += 3;
		str = ws_sk(str);
		check_xpm(str);
		if(data->so_tex.path) ft_error("Duplicate SO");
		data->so_tex.path = ft_strdup(str);
		return(1);
	}
	return(0);
}
int is_no(char *str , s_parser_data *data)
{
	if(ft_strncmp(str,"NO ",3) == 0)
	{
		str += 3;
		str = ws_sk(str);
		check_xpm(str);
		if(data->no_tex.path) ft_error("Duplicate NO");
		data->no_tex.path = ft_strdup(str);
		return(1);
	}
	return(0);
}

int is_we(char *str , s_parser_data *data)
{
	if(ft_strncmp(str,"WE ",3) == 0)
	{
		str += 3;
		str = ws_sk(str);
		check_xpm(str);
		if(data->we_tex.path) ft_error("Duplicate WE");
		data->we_tex.path = ft_strdup(str);
		return(1);
	}
	return(0);
}
int is_ea(char *str , s_parser_data *data)
{
	if(ft_strncmp(str,"EA ",3) == 0)
	{
		str += 3;
		str = ws_sk(str);
		check_xpm(str);
		if(data->ea_tex.path) ft_error("Duplicate EA");
		data->ea_tex.path = ft_strdup(str);
		return(1);
	}
	return(0);
}
int texter(char *line , s_parser_data *data)
{
	char *p = ws_sk(line);
	if(is_no(p,data))
		return(1);
	if(is_so(p,data))
		return(1);
	if(is_we(p,data))
		return(1);
	if(is_ea(p,data))
		return(1);
	return(0);
}
