#include "../headers/cub3.h"


void check_virgule(char *str)
{
	int comma_count = 0;
	while(*str && (*str == ' ' || *str == '\n')) str++;
	while(*str && *str != '\n')
	{
		if(*str == ',')
			comma_count++;
		str++;
	}
	if(comma_count != 2)
		ft_error("RGB must have two commas");
}

void get_rgb(char **p, int *r , int *g , int *b)
{
   check_virgule(*p);
   
   while (**p && **p == ' ') (*p)++;
   if (!ft_isdigit(**p))
       ft_error("RGB values must be numbers");
   *r = ft_atoi(*p);
   while (**p && ft_isdigit(**p)) (*p)++;  
   while (**p && **p == ' ') (*p)++;       
   if (**p != ',')
       ft_error("RGB values must be separated by commas");
   (*p)++;  
   
   while (**p && **p == ' ') (*p)++;
   if (!ft_isdigit(**p))
       ft_error("RGB values must be numbers");
   *g = ft_atoi(*p);
   while (**p && ft_isdigit(**p)) (*p)++;  
   while (**p && **p == ' ') (*p)++;       
   if (**p != ',')
       ft_error("RGB values must be separated by commas");
   (*p)++;   

   while (**p && **p == ' ') (*p)++;
   if (!ft_isdigit(**p))
       ft_error("RGB values must be numbers");
   *b = ft_atoi(*p);
   while (**p && ft_isdigit(**p)) (*p)++;  
   
   while (**p && **p == ' ') (*p)++;
   if (**p != '\0' && **p != '\n')
       ft_error("Invalid characters after RGB values");
}

void set_color(s_parser_data *data , char type, int r , int g , int b)
{
	if (type == 'F')
    {
        if (data->flor->r != -1) ft_error("Duplicate floor color");
        data->flor->r = r; data->flor->g = g; data->flor->b = b;
        data->flor->rgb = (r << 16) | (g << 8) | b;
    }
	else if(type == 'C')
    {
        if (data->ceiling->r != -1) ft_error("Duplicate ceiling color");
        data->ceiling->r = r; data->ceiling->g = g; data->ceiling->b = b;
        data->ceiling->rgb = (r << 16) | (g << 8) | b;
    }
}

int color(char *line , s_parser_data *data)
{
	char *str;
	str = ws_sk(line);
	int r;
	int g;
	int b;
	if(*str != 'F' && *str != 'C')
		return(0);
	char type = *str;
	str += 1;
	str = ws_sk(str);
	get_rgb(&str,&r,&g,&b);
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
        ft_error("RGB must be 0-255");
	set_color(data,type , r , g , b);
	return(1);
}
